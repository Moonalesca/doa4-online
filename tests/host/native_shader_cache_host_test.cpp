// Host test for src/render/doa4_native_shader_cache.h/.cpp (container parser, SHA-256,
// runtime OS d3dcompiler_47.dll compiler, and persistent D4SC disk cache).
// Built and run by run_native_shader_cache_test.bat (uses rex headers from %REXSDK_DIR%).
// Zero game bytes: all Xbox 360 shader containers and Xenos microcode are synthetic.

#include "render/doa4_native_msl.h"
#include "render/doa4_native_shader_cache.h"
#include "render/doa4_native_tier1_3d.h"

#include <atomic>
#include <barrier>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <thread>
#include <vector>

#include <rex/xenos/fetch.h>
#include <rex/xenos/format.h>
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
using doa4::native_render::ComputeVariantKey;
using doa4::native_render::GuestVertexDeclKey;
using doa4::native_render::GuestVertexElement;
using doa4::native_render::IsValidMslPayload;
using doa4::native_render::kMaxVariantManifestEntries;
using doa4::native_render::kSdlShaderFormatDxbc;
using doa4::native_render::kSdlShaderFormatMetallib;
using doa4::native_render::kSdlShaderFormatMsl;
using doa4::native_render::kSdlShaderFormatSpirv;
using doa4::native_render::kTranslatorVersion;
using doa4::native_render::LoadShaderVariantManifest;
using doa4::native_render::NativeShaderCache;
using doa4::native_render::NativeShaderCacheStats;
using doa4::native_render::ParsedGuestShader;
using doa4::native_render::ParseGuestShaderContainer;
using doa4::native_render::ParseGuestShaderRuntimeObject;
using doa4::native_render::SaveShaderVariantManifest;
using doa4::native_render::Sha256Digest;
using doa4::native_render::ShaderEntrypointName;
using doa4::native_render::ShaderFormatKind;
using doa4::native_render::ShaderVariantManifestEntry;
using doa4::native_render::ToSdlDeviceShaderFormats;
using doa4::native_render::ToSdlShaderFormat;
using doa4::native_render::XenosConstSlotRange;
using doa4::native_render::XenosShaderStage;
using rex::xenos::FetchOpDimension;
using rex::xenos::SignedRepeatingFractionMode;
using rex::xenos::VertexFormat;
using rex::xenos::ucode::AluScalarOpcode;
using rex::xenos::ucode::AluVectorOpcode;
using rex::xenos::ucode::ControlFlowOpcode;
using rex::xenos::ucode::ExportRegister;
using rex::xenos::ucode::FetchDestinationSwizzle;
using rex::xenos::ucode::FetchOpcode;

struct RawCf {
  uint32_t d0 = 0;
  uint32_t d1 = 0;
};

struct RawInstr {
  uint32_t d0 = 0;
  uint32_t d1 = 0;
  uint32_t d2 = 0;
};

void WriteBeU32(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0u] = static_cast<uint8_t>((v >> 24u) & 0xFFu);
  buf[off + 1u] = static_cast<uint8_t>((v >> 16u) & 0xFFu);
  buf[off + 2u] = static_cast<uint8_t>((v >> 8u) & 0xFFu);
  buf[off + 3u] = static_cast<uint8_t>(v & 0xFFu);
}

void PushBeU32(std::vector<uint8_t>& buf, uint32_t v) {
  buf.push_back(static_cast<uint8_t>((v >> 24u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>((v >> 16u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>(v & 0xFFu));
}

void PackCfPair(const RawCf& a, const RawCf& b, uint32_t out[3]) {
  out[0] = a.d0;
  out[1] = (a.d1 & 0xFFFFu) | ((b.d0 & 0xFFFFu) << 16u);
  out[2] = ((b.d0 >> 16u) & 0xFFFFu) | ((b.d1 & 0xFFFFu) << 16u);
}

std::vector<uint32_t> BuildShader(const std::vector<RawCf>& cfs,
                                  const std::vector<RawInstr>& body) {
  std::vector<RawCf> padded = cfs;
  if ((padded.size() & 1u) != 0u) {
    padded.push_back(RawCf{0u, static_cast<uint32_t>(ControlFlowOpcode::kNop) << 12u});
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

RawCf MakeCfExec(uint32_t addr, uint32_t count, uint32_t seq, bool is_end) {
  RawCf cf;
  cf.d0 = (addr & 0xFFFu) | ((count & 0x7u) << 12u) | ((seq & 0xFFFu) << 16u);
  const ControlFlowOpcode op = is_end ? ControlFlowOpcode::kExecEnd : ControlFlowOpcode::kExec;
  cf.d1 = (1u << 9u) | (static_cast<uint32_t>(op) << 12u);
  return cf;
}

RawCf MakeCfCondJmp(uint32_t target,
                    bool uncond,
                    bool predicated = false,
                    uint32_t bool_addr = 0u,
                    bool cond = true) {
  RawCf cf;
  cf.d0 = (target & 0x1FFFu) | ((uncond ? 1u : 0u) << 13u) | ((predicated ? 1u : 0u) << 14u);
  cf.d1 = ((bool_addr & 0xFFu) << 2u) | ((cond ? 1u : 0u) << 10u) |
          (static_cast<uint32_t>(ControlFlowOpcode::kCondJmp) << 12u);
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
  return static_cast<uint32_t>(x) | (static_cast<uint32_t>(y) << 3u) |
         (static_cast<uint32_t>(z) << 6u) | (static_cast<uint32_t>(w) << 9u);
}

RawInstr MakeVfetch(uint32_t vf_slot,
                    uint32_t src_reg,
                    uint32_t dst_reg,
                    uint32_t dst_swiz,
                    VertexFormat fmt,
                    uint32_t stride_dwords,
                    int32_t offset_dwords) {
  const uint32_t const_index = vf_slot / 3u;
  const uint32_t const_index_sel = vf_slot % 3u;
  RawInstr ins;
  ins.d0 = static_cast<uint32_t>(FetchOpcode::kVertexFetch) | ((src_reg & 0x3Fu) << 5u) |
           ((dst_reg & 0x3Fu) << 12u) | (1u << 19u) | ((const_index & 0x1Fu) << 20u) |
           ((const_index_sel & 0x3u) << 25u);
  ins.d1 = (dst_swiz & 0xFFFu) |
           (static_cast<uint32_t>(SignedRepeatingFractionMode::kZeroClampMinusOne) << 14u) |
           (static_cast<uint32_t>(fmt) << 16u);
  ins.d2 = (stride_dwords & 0xFFu) | ((static_cast<uint32_t>(offset_dwords) & 0x7FFFFFu) << 8u);
  return ins;
}

RawInstr MakeTfetch2d(uint32_t tf_slot, uint32_t src_reg, uint32_t dst_reg, uint32_t dst_swiz) {
  RawInstr ins;
  const uint32_t src_swiz = 0u | (1u << 2u) | (2u << 4u);
  ins.d0 = static_cast<uint32_t>(FetchOpcode::kTextureFetch) | ((src_reg & 0x3Fu) << 5u) |
           ((dst_reg & 0x3Fu) << 12u) | (1u << 19u) | ((tf_slot & 0x1Fu) << 20u) |
           ((src_swiz & 0x3Fu) << 26u);
  ins.d1 = (dst_swiz & 0xFFFu) | (3u << 12u) | (3u << 14u) | (3u << 16u) | (7u << 18u) |
           (7u << 21u) | (3u << 24u) | (3u << 26u);
  ins.d2 = (static_cast<uint32_t>(FetchOpDimension::k2D) << 14u);
  return ins;
}

RawInstr MakeAluExportMov(uint32_t exp_reg, uint32_t mask, uint32_t src_reg) {
  RawInstr ins;
  ins.d0 = (exp_reg & 0x3Fu) | (1u << 15u) | ((mask & 0xFu) << 16u) |
           (static_cast<uint32_t>(AluScalarOpcode::kRetainPrev) << 26u);
  ins.d1 = 0u;
  ins.d2 = (src_reg & 0xFFu) | ((src_reg & 0xFFu) << 8u) | ((src_reg & 0xFFu) << 16u) |
           (static_cast<uint32_t>(AluVectorOpcode::kMax) << 24u) | (1u << 29u) | (1u << 30u) |
           (1u << 31u);
  return ins;
}

std::vector<uint32_t> BuildSyntheticVsUcode() {
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 3u, MakeSeq({true, false, false}), true),
  };
  std::vector<RawInstr> body = {
      // Microcode instruction index 1 (body index 0): vfetch vf95 FLOAT3 -> r0
      MakeVfetch(95u, 0u, 0u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, 8u, 0),
      // Microcode instruction index 2: export oPos = r0
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
      // Microcode instruction index 3: export o0 = r0
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator0), 0xFu, 0u),
  };
  return BuildShader(cfs, body);
}

std::vector<uint32_t> BuildSyntheticPsUcode() {
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 2u, MakeSeq({true, false}), true),
  };
  std::vector<RawInstr> body = {
      MakeTfetch2d(0u, 0u, 1u, dst_xyzw),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  return BuildShader(cfs, body);
}

std::vector<uint8_t> BuildSyntheticVsContainer(const std::vector<uint32_t>& ucode_le,
                                               uint32_t sq_program_cntl,
                                               uint32_t sq_context_misc,
                                               bool no_remap,
                                               uint32_t vfetch_instr_index,
                                               uint8_t usage,
                                               uint8_t usage_index,
                                               const std::vector<uint32_t>& vs_outputs_packed) {
  const uint32_t prog_hdr_off = 0x18u;
  const uint32_t vertex_input_count = 1u;
  const uint32_t vertex_fetch_count = 1u;
  const uint32_t io_count = static_cast<uint32_t>(vs_outputs_packed.size());
  const uint32_t prog_hdr_size =
      0x28u + (vertex_input_count + vertex_fetch_count + io_count) * 4u;
  const uint32_t header_size = prog_hdr_off + prog_hdr_size;
  const uint32_t ucode_bytes = static_cast<uint32_t>(ucode_le.size() * 4u);

  std::vector<uint8_t> blob;
  blob.reserve(header_size + ucode_bytes);
  PushBeU32(blob, 0x102A1101u);  // low 7 bits nonzero -> VS
  PushBeU32(blob, header_size);
  PushBeU32(blob, ucode_bytes);
  PushBeU32(blob, 0u);  // defConstTableOffset
  PushBeU32(blob, 0u);  // constantTableOffset
  PushBeU32(blob, prog_hdr_off);

  // progHdr
  PushBeU32(blob, sq_program_cntl);
  PushBeU32(blob, sq_context_misc);
  PushBeU32(blob, 0u);  // +0x08
  PushBeU32(blob, 0u);  // +0x0C
  PushBeU32(blob, ((io_count & 0x1Fu) << 5u) | (no_remap ? 0x40000u : 0u));  // +0x10
  PushBeU32(blob, 0u);  // +0x14
  PushBeU32(blob, vertex_input_count);  // +0x18
  PushBeU32(blob, vertex_fetch_count);  // +0x1C
  PushBeU32(blob, io_count);            // +0x20
  PushBeU32(blob, 0u);                  // +0x24
  PushBeU32(blob, 0u);                  // vertexInput[0]
  PushBeU32(blob, (vfetch_instr_index & 0xFFFu) | (static_cast<uint32_t>(usage & 0xFu) << 12u) |
                      (static_cast<uint32_t>(usage_index & 0xFu) << 16u));  // vertexFetches[0]
  for (uint32_t out_w : vs_outputs_packed) {
    PushBeU32(blob, out_w);
  }
  for (uint32_t w : ucode_le) {
    PushBeU32(blob, w);
  }
  return blob;
}

std::vector<uint8_t> BuildSyntheticPsContainer(const std::vector<uint32_t>& ucode_le,
                                               uint32_t sq_program_cntl,
                                               uint32_t sq_context_misc,
                                               uint32_t sq_interpolator_cntl,
                                               bool no_remap,
                                               const std::vector<uint32_t>& ps_inputs_packed) {
  const uint32_t prog_hdr_off = 0x18u;
  const uint32_t io_count = static_cast<uint32_t>(ps_inputs_packed.size());
  const uint32_t prog_hdr_size = 0x20u + io_count * 4u;
  const uint32_t header_size = prog_hdr_off + prog_hdr_size;
  const uint32_t ucode_bytes = static_cast<uint32_t>(ucode_le.size() * 4u);

  std::vector<uint8_t> blob;
  blob.reserve(header_size + ucode_bytes);
  PushBeU32(blob, 0x102A1100u);  // low 7 bits == 0 -> PS
  PushBeU32(blob, header_size);
  PushBeU32(blob, ucode_bytes);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, prog_hdr_off);

  // progHdr
  PushBeU32(blob, sq_program_cntl);
  PushBeU32(blob, sq_context_misc);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, ((io_count & 0x1Fu) << 5u) | (no_remap ? 0x20000u : 0u));
  PushBeU32(blob, 0u);
  PushBeU32(blob, sq_interpolator_cntl);
  PushBeU32(blob, 0u);
  for (uint32_t in_w : ps_inputs_packed) {
    PushBeU32(blob, in_w);
  }
  for (uint32_t w : ucode_le) {
    PushBeU32(blob, w);
  }
  return blob;
}

void TestSha256Vectors() {
  const Sha256Digest empty = ComputeSha256("", 0u);
  CHECK(empty.Hex() == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
  CHECK(ComputeSha256(nullptr, 0u) == empty);
  CHECK(empty.Low64() != 0u);

  const Sha256Digest abc = ComputeSha256("abc", 3u);
  CHECK(abc.Hex() == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
  CHECK(abc != empty);

  const std::string multi(1000u, 'a');
  const Sha256Digest d1000 = ComputeSha256(multi.data(), multi.size());
  CHECK(d1000.Hex() == "41edece42d63e8d9bf515a9ba6932e1c20cbc9f5a5d134645adb5db1b9737ea3");
}

void TestParseGuestShaderContainerVsAndPs() {
  const std::vector<uint32_t> vs_ucode = BuildSyntheticVsUcode();
  const std::vector<uint32_t> vs_outs = {
      0x50u | (0u << 8u) | (0xFu << 12u),
      0x51u | (1u << 8u) | (0x3u << 12u),
  };
  const std::vector<uint8_t> vs_blob =
      BuildSyntheticVsContainer(vs_ucode, 0x00100003u, 0x00040000u, true, 1u, 5u, 2u, vs_outs);

  ParsedGuestShader vs_parsed;
  CHECK(ParseGuestShaderContainer(vs_blob.data(), vs_blob.size(), &vs_parsed));
  CHECK(vs_parsed.stage == XenosShaderStage::kVertex);
  CHECK(vs_parsed.sq_program_cntl == 0x00100003u);
  CHECK(vs_parsed.sq_context_misc == 0x00040000u);
  CHECK(vs_parsed.no_remap);
  CHECK(vs_parsed.host_ucode_dwords == vs_ucode);
  CHECK(vs_parsed.ucode_hash ==
        ComputeSha256(vs_ucode.data(), vs_ucode.size() * sizeof(uint32_t)));
  CHECK(vs_parsed.interpolators.size() == 2u);
  CHECK(vs_parsed.interpolators[0].semantic_id == 0x50u);
  CHECK(vs_parsed.interpolators[0].reg_index == 0u);
  CHECK(vs_parsed.interpolators[0].comp_mask == 0xFu);
  CHECK(vs_parsed.interpolators[1].semantic_id == 0x51u);
  CHECK(vs_parsed.interpolators[1].reg_index == 1u);
  CHECK(vs_parsed.interpolators[1].comp_mask == 0x3u);
  CHECK(vs_parsed.vfetch_patches.size() == 1u);
  CHECK(vs_parsed.vfetch_patches[0].instr_index == 1u);
  CHECK(vs_parsed.vfetch_patches[0].usage == 5u);
  CHECK(vs_parsed.vfetch_patches[0].usage_index == 2u);
  CHECK(vs_parsed.vfetch_patches[0].orig_dwords[0] == vs_ucode[3u]);
  CHECK(vs_parsed.vfetch_patches[0].orig_dwords[1] == vs_ucode[4u]);
  CHECK(vs_parsed.vfetch_patches[0].orig_dwords[2] == vs_ucode[5u]);

  // PS container
  const std::vector<uint32_t> ps_ucode = BuildSyntheticPsUcode();
  const std::vector<uint32_t> ps_ins = {
      0x50u | (0u << 8u) | (0xFu << 12u),
      0x52u | (2u << 8u) | (0x7u << 12u),
  };
  const std::vector<uint8_t> ps_blob =
      BuildSyntheticPsContainer(ps_ucode, 0x00000200u, 0x00000100u, 0x0000ABCDu, false, ps_ins);

  ParsedGuestShader ps_parsed;
  CHECK(ParseGuestShaderContainer(ps_blob.data(), ps_blob.size(), &ps_parsed));
  CHECK(ps_parsed.stage == XenosShaderStage::kPixel);
  CHECK(ps_parsed.sq_program_cntl == 0x00000200u);
  CHECK(ps_parsed.sq_context_misc == 0x00000100u);
  CHECK(ps_parsed.sq_interpolator_cntl == 0x0000ABCDu);
  CHECK(!ps_parsed.no_remap);
  CHECK(ps_parsed.host_ucode_dwords == ps_ucode);
  CHECK(ps_parsed.vfetch_patches.empty());
  CHECK(ps_parsed.interpolators.size() == 2u);
  CHECK(ps_parsed.interpolators[0].semantic_id == 0x50u);
  CHECK(ps_parsed.interpolators[0].reg_index == 0u);
  CHECK(ps_parsed.interpolators[0].comp_mask == 0xFu);
  CHECK(ps_parsed.interpolators[1].semantic_id == 0x52u);
  CHECK(ps_parsed.interpolators[1].reg_index == 2u);
  CHECK(ps_parsed.interpolators[1].comp_mask == 0x7u);

  // Reject malformed / truncated / overflowing blobs without clobbering `out`.
  ParsedGuestShader sentinel = vs_parsed;
  CHECK(!ParseGuestShaderContainer(nullptr, vs_blob.size(), &sentinel));
  CHECK(!ParseGuestShaderContainer(vs_blob.data(), 0x17u, &sentinel));
  CHECK(!ParseGuestShaderContainer(vs_blob.data(), vs_blob.size() - 1u, &sentinel));
  CHECK(sentinel.sq_program_cntl == vs_parsed.sq_program_cntl);

  {
    std::vector<uint8_t> bad = vs_blob;
    WriteBeU32(bad, 0x08u, 0u);  // microcodeSize == 0
    CHECK(!ParseGuestShaderContainer(bad.data(), bad.size(), &sentinel));
  }
  {
    std::vector<uint8_t> bad = vs_blob;
    WriteBeU32(bad, 0x08u, 65544u);  // microcodeSize > 65536
    CHECK(!ParseGuestShaderContainer(bad.data(), bad.size(), &sentinel));
  }
  {
    std::vector<uint8_t> bad = vs_blob;
    WriteBeU32(bad, 0x08u, 16u);  // not multiple of 12
    CHECK(!ParseGuestShaderContainer(bad.data(), bad.size(), &sentinel));
  }
  {
    std::vector<uint8_t> bad = vs_blob;
    WriteBeU32(bad, 0x14u, 0xFFFFFFF0u);  // overflowing progHdr offset
    CHECK(!ParseGuestShaderContainer(bad.data(), bad.size(), &sentinel));
  }
  {
    std::vector<uint8_t> bad = vs_blob;
    WriteBeU32(bad, 0x04u, 0x1Au);  // unaligned headerSize
    CHECK(!ParseGuestShaderContainer(bad.data(), bad.size(), &sentinel));
  }
  {
    std::vector<uint8_t> bad = vs_blob;
    // vertexFetchCount == 33 (> 32)
    WriteBeU32(bad, 0x18u + 0x1Cu, 33u);
    CHECK(!ParseGuestShaderContainer(bad.data(), bad.size(), &sentinel));
  }
  {
    std::vector<uint8_t> bad = vs_blob;
    // vertexFetches[0] instr_index == 99 (>= instr_count)
    WriteBeU32(bad, 0x18u + 0x2Cu, 99u | (5u << 12u));
    CHECK(!ParseGuestShaderContainer(bad.data(), bad.size(), &sentinel));
  }
  {
    std::vector<uint8_t> bad = ps_blob;
    // io_count == 31 exceeding headerSize
    WriteBeU32(bad, 0x18u + 0x10u, 31u << 5u);
    CHECK(!ParseGuestShaderContainer(bad.data(), bad.size(), &sentinel));
  }
  CHECK(sentinel.sq_program_cntl == vs_parsed.sq_program_cntl);
}

void TestParseGuestShaderRuntimeObjectVsAndPs() {
  const std::vector<uint32_t> vs_ucode = BuildSyntheticVsUcode();
  const std::vector<uint32_t> vs_outs = {0x50u | (0u << 8u) | (0xFu << 12u)};
  const std::vector<uint8_t> vs_blob =
      BuildSyntheticVsContainer(vs_ucode, 0x00000003u, 0u, false, 1u, 5u, 0u, vs_outs);

  ParsedGuestShader vs_container;
  CHECK(ParseGuestShaderContainer(vs_blob.data(), vs_blob.size(), &vs_container));

  std::vector<uint8_t> guest_ram(0x8000u, 0u);
  const uint32_t vs_obj_va = 0x1000u;
  const uint32_t vs_ucode_va = 0x4000u;
  const uint32_t vs_hdr_size = 0x18u + 0x28u + 3u * 4u;
  std::memcpy(guest_ram.data() + vs_obj_va + 0x250u, vs_blob.data(), vs_hdr_size);
  WriteBeU32(guest_ram, vs_obj_va + 0x28u, vs_ucode_va);
  WriteBeU32(guest_ram, vs_obj_va + 0x34u, 1u);
  WriteBeU32(guest_ram, vs_obj_va + 0x38u, 1u | (5u << 12u) | (0u << 16u));

  // Copy microcode into guest RAM, then overwrite instruction 1 with bogus patched dwords.
  for (size_t i = 0; i < vs_ucode.size(); ++i) {
    WriteBeU32(guest_ram, vs_ucode_va + i * 4u, vs_ucode[i]);
  }
  WriteBeU32(guest_ram, vs_ucode_va + 12u, 0xDEADBEEFu);
  WriteBeU32(guest_ram, vs_ucode_va + 16u, 0xCAFEBABEu);
  WriteBeU32(guest_ram, vs_ucode_va + 20u, 0x12345678u);
  // Original unpatched BE instruction stored at D3dVertexShader + 0xB8.
  WriteBeU32(guest_ram, vs_obj_va + 0xB8u, vs_ucode[3u]);
  WriteBeU32(guest_ram, vs_obj_va + 0xBCu, vs_ucode[4u]);
  WriteBeU32(guest_ram, vs_obj_va + 0xC0u, vs_ucode[5u]);

  ParsedGuestShader vs_runtime;
  CHECK(ParseGuestShaderRuntimeObject(guest_ram.data(), vs_obj_va, XenosShaderStage::kVertex,
                                      &vs_runtime));
  CHECK(vs_runtime.ucode_hash == vs_container.ucode_hash);
  CHECK(vs_runtime.host_ucode_dwords == vs_ucode);
  CHECK(vs_runtime.vfetch_patches.size() == 1u);
  CHECK(vs_runtime.vfetch_patches[0].instr_index == 1u);
  CHECK(vs_runtime.vfetch_patches[0].usage == 5u);
  CHECK(vs_runtime.vfetch_patches[0].usage_index == 0u);
  CHECK(vs_runtime.vfetch_patches[0].orig_dwords[0] == vs_ucode[3u]);
  CHECK(vs_runtime.vfetch_patches[0].orig_dwords[1] == vs_ucode[4u]);
  CHECK(vs_runtime.vfetch_patches[0].orig_dwords[2] == vs_ucode[5u]);
  CHECK(!ParseGuestShaderRuntimeObject(guest_ram.data(), vs_obj_va, XenosShaderStage::kPixel,
                                       &vs_runtime));
  CHECK(!ParseGuestShaderRuntimeObject(nullptr, vs_obj_va, XenosShaderStage::kVertex, &vs_runtime));
  CHECK(!ParseGuestShaderRuntimeObject(guest_ram.data(), 0u, XenosShaderStage::kVertex,
                                       &vs_runtime));

  // Runtime D3dPixelShader at +0x0C / +0x34.
  const std::vector<uint32_t> ps_ucode = BuildSyntheticPsUcode();
  const std::vector<uint32_t> ps_ins = {0x50u | (0u << 8u) | (0xFu << 12u)};
  const std::vector<uint8_t> ps_blob =
      BuildSyntheticPsContainer(ps_ucode, 0x00000200u, 0u, 0x55u, false, ps_ins);
  ParsedGuestShader ps_container;
  CHECK(ParseGuestShaderContainer(ps_blob.data(), ps_blob.size(), &ps_container));

  const uint32_t ps_obj_va = 0x2000u;
  const uint32_t ps_ucode_va = 0x5000u;
  const uint32_t ps_hdr_size = 0x18u + 0x20u + 4u;
  std::memcpy(guest_ram.data() + ps_obj_va + 0x34u, ps_blob.data(), ps_hdr_size);
  WriteBeU32(guest_ram, ps_obj_va + 0x0Cu, ps_ucode_va);
  for (size_t i = 0; i < ps_ucode.size(); ++i) {
    WriteBeU32(guest_ram, ps_ucode_va + i * 4u, ps_ucode[i]);
  }

  ParsedGuestShader ps_runtime;
  CHECK(ParseGuestShaderRuntimeObject(guest_ram.data(), ps_obj_va, XenosShaderStage::kPixel,
                                      &ps_runtime));
  CHECK(ps_runtime.ucode_hash == ps_container.ucode_hash);
  CHECK(ps_runtime.host_ucode_dwords == ps_ucode);
  CHECK(ps_runtime.sq_interpolator_cntl == 0x55u);
}

std::filesystem::path MakeUniqueTempDir() {
  static std::atomic<uint64_t> seq{0};
  const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
  return std::filesystem::temp_directory_path() /
         ("doa4_native_shader_cache_test_" + std::to_string(now) + "_" +
          std::to_string(seq.fetch_add(1u)));
}

void TestDiskCacheRoundtripAndCorruption() {
  const std::vector<uint32_t> vs_ucode = BuildSyntheticVsUcode();
  const std::vector<uint32_t> vs_outs = {0x50u | (0u << 8u) | (0xFu << 12u)};
  const std::vector<uint8_t> vs_blob =
      BuildSyntheticVsContainer(vs_ucode, 0x00000003u, 0u, false, 1u, 5u, 0u, vs_outs);
  ParsedGuestShader vs_parsed;
  CHECK(ParseGuestShaderContainer(vs_blob.data(), vs_blob.size(), &vs_parsed));

  const std::vector<uint32_t> ps_ucode = BuildSyntheticPsUcode();
  const std::vector<uint32_t> ps_ins = {0x50u | (0u << 8u) | (0xFu << 12u)};
  const std::vector<uint8_t> ps_blob =
      BuildSyntheticPsContainer(ps_ucode, 0x00000200u, 0u, 0u, false, ps_ins);
  ParsedGuestShader ps_parsed;
  CHECK(ParseGuestShaderContainer(ps_blob.data(), ps_blob.size(), &ps_parsed));

  GuestVertexDeclKey decl;
  decl.element_count = 1u;
  // usage=5 (TEXCOORD), usage_index=0, stream=2 -> vf93, offset=16, FLOAT4 (0x26), swiz X,Y,Z,1.
  decl.elements[0] = GuestVertexElement{2u, 16u, 0x2C23A6u, 0u, 5u, 0u};
  decl.stream_strides_dwords[2] = 6u;

  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const std::filesystem::path version_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion));

  // Compile & persist with cache #1.
  NativeShaderCache cache1;
  cache1.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader vs1 = cache1.GetOrCompile(vs_parsed, &decl, 0u, false, false, {});
  CHECK(vs1.ok);
  CHECK(!vs1.from_disk_cache);
  CHECK(vs1.dxbc.size() >= 4u && std::memcmp(vs1.dxbc.data(), "DXBC", 4u) == 0);
  CHECK(vs1.num_storage_buffers == 1u);
  CHECK(vs1.vfetch_buffers.size() == 1u);
  // Verifies container-relative instr_index=1 matched body_idx=0 and remapped to stream 2 (vf93).
  CHECK(vs1.vfetch_buffers[0].vf_slot == 93u);
  CHECK(vs1.semantic_ids.size() == 1u && vs1.semantic_ids[0] == 0x50u);

  const CompiledTier2Shader ps1 = cache1.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {});
  CHECK(ps1.ok);
  CHECK(!ps1.from_disk_cache);
  CHECK(ps1.dxbc.size() >= 4u && std::memcmp(ps1.dxbc.data(), "DXBC", 4u) == 0);
  CHECK(ps1.num_samplers == 1u);
  CHECK(ps1.samplers.size() == 1u && ps1.samplers[0].guest_slot == 0u);
  CHECK(ps1.semantic_ids.size() == 1u && ps1.semantic_ids[0] == 0x50u);

  std::vector<std::filesystem::path> cache_files;
  for (const auto& entry : std::filesystem::directory_iterator(version_dir, ec)) {
    if (entry.path().extension() == ".dxbc") {
      cache_files.push_back(entry.path());
    }
  }
  CHECK(cache_files.size() == 2u);
  if (!cache_files.empty()) {
    std::ifstream ifs(cache_files[0], std::ios::binary);
    char magic[4]{};
    ifs.read(magic, 4);
    CHECK(ifs.gcount() == 4 && std::memcmp(magic, "D4SC", 4u) == 0);
  }

  // Fresh cache #2 hits disk cleanly with byte-identical DXBC + metadata.
  NativeShaderCache cache2;
  cache2.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader vs2 = cache2.GetOrCompile(vs_parsed, &decl, 0u, false, false, {});
  CHECK(vs2.ok);
  CHECK(vs2.from_disk_cache);
  CHECK(vs2.dxbc == vs1.dxbc);
  CHECK(vs2.num_storage_buffers == vs1.num_storage_buffers);
  CHECK(vs2.vfetch_buffers.size() == 1u && vs2.vfetch_buffers[0].vf_slot == 93u);
  CHECK(vs2.semantic_ids == vs1.semantic_ids);

  const CompiledTier2Shader ps2 = cache2.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {});
  CHECK(ps2.ok);
  CHECK(ps2.from_disk_cache);
  CHECK(ps2.dxbc == ps1.dxbc);
  CHECK(ps2.num_samplers == ps1.num_samplers);
  CHECK(ps2.semantic_ids == ps1.semantic_ids);

  // Corrupt all .dxbc files (flip one byte inside payload/CRC) -> clean fallback recompile.
  for (const auto& path : cache_files) {
    std::fstream fs(path, std::ios::in | std::ios::out | std::ios::binary);
    CHECK(fs.is_open());
    fs.seekg(0, std::ios::end);
    const std::streamoff sz = fs.tellg();
    CHECK(sz > 20);
    const std::streamoff flip_pos = sz - 5;
    fs.seekg(flip_pos);
    char b = 0;
    fs.read(&b, 1);
    b = static_cast<char>(b ^ 0x5Au);
    fs.seekp(flip_pos);
    fs.write(&b, 1);
  }

  NativeShaderCache cache3;
  cache3.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader vs3 = cache3.GetOrCompile(vs_parsed, &decl, 0u, false, false, {});
  CHECK(vs3.ok);
  CHECK(!vs3.from_disk_cache);
  CHECK(vs3.dxbc == vs1.dxbc);

  // Repair persisted: fresh cache #4 hits disk again.
  NativeShaderCache cache4;
  cache4.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader vs4 = cache4.GetOrCompile(vs_parsed, &decl, 0u, false, false, {});
  CHECK(vs4.ok);
  CHECK(vs4.from_disk_cache);
  CHECK(vs4.dxbc == vs1.dxbc);

  // Empty cache directory disables disk I/O cleanly.
  NativeShaderCache cache_mem;
  cache_mem.SetCacheDirectory({});
  const CompiledTier2Shader vs_mem = cache_mem.GetOrCompile(vs_parsed, &decl, 0u, false, false, {});
  CHECK(vs_mem.ok);
  CHECK(!vs_mem.from_disk_cache);
  CHECK(vs_mem.dxbc == vs1.dxbc);

  // Filtered VS variant uses a distinct cache key and persists exact PS semantic subset.
  const std::vector<uint8_t> filt_sems = {0x55u, 0x50u};
  const CompiledTier2Shader vs_filt1 =
      cache1.GetOrCompile(vs_parsed, &decl, 0u, false, true, filt_sems);
  CHECK(vs_filt1.ok);
  CHECK(!vs_filt1.from_disk_cache);
  CHECK(vs_filt1.semantic_ids == (std::vector<uint8_t>{0x50u, 0x55u}));
  const CompiledTier2Shader vs_filt2 =
      cache4.GetOrCompile(vs_parsed, &decl, 0u, false, true, {0x50u, 0x55u});
  CHECK(vs_filt2.ok);
  CHECK(vs_filt2.from_disk_cache);
  CHECK(vs_filt2.dxbc == vs_filt1.dxbc);
  CHECK(vs_filt2.semantic_ids == (std::vector<uint8_t>{0x50u, 0x55u}));

  // Invalid HLSL returns clean compile error.
  std::vector<uint8_t> bad_dxbc;
  std::string err;
  CHECK(!cache_mem.CompileHlslToDxbc("definitely not valid hlsl!", XenosShaderStage::kPixel,
                                     bad_dxbc, err));
  CHECK(!err.empty());

  // Empty shader fails gracefully.
  ParsedGuestShader empty_shader;
  const CompiledTier2Shader bad_res =
      cache_mem.GetOrCompile(empty_shader, nullptr, 0u, false, false, {});
  CHECK(!bad_res.ok);
  CHECK(!bad_res.error.empty());

  std::filesystem::remove_all(tmp_root, ec);
}

void TestIrreducibleOptLevel0Fallback() {
  std::vector<RawCf> cfs = {
      MakeCfExec(2u, 1u, MakeSeq({false}), false),
      MakeCfCondJmp(0u, false, true, 0u, true),
      MakeCfExec(2u, 1u, MakeSeq({false}), true),
  };
  std::vector<RawInstr> body = {
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  doa4::native_render::XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 1u;
  const doa4::native_render::TranslatedHlslResult tr =
      doa4::native_render::TranslateXenosUcodeToHlsl(in);
  CHECK(tr.ok);
  CHECK(tr.used_cf_state_machine);

  NativeShaderCache cache;
  cache.SetCacheDirectory({});
  std::vector<uint8_t> dxbc_o0;
  std::string err;
  CHECK(cache.CompileHlslToDxbc(tr.hlsl, XenosShaderStage::kVertex, dxbc_o0, err, true));
  CHECK(dxbc_o0.size() >= 4u && std::memcmp(dxbc_o0.data(), "DXBC", 4u) == 0);

  ParsedGuestShader parsed;
  parsed.stage = XenosShaderStage::kVertex;
  parsed.host_ucode_dwords = ucode;
  parsed.ucode_hash = ComputeSha256(ucode.data(), ucode.size() * sizeof(uint32_t));
  parsed.sq_program_cntl = 1u;
  const CompiledTier2Shader compiled = cache.GetOrCompile(parsed, nullptr, 0u, false, false, {});
  CHECK(compiled.ok);
  CHECK(compiled.dxbc == dxbc_o0);
}

void TestLargeHlslFastCompileThreshold() {
  // Build a straight-line VS (no CF state machine) whose translated HLSL exceeds the 2 KiB
  // fast-compile threshold so GetOrCompile takes the SKIP_OPTIMIZATION path.
  auto make_alu_add = [](uint32_t dst_reg, uint32_t s0_reg, uint32_t s1_reg) {
    RawInstr ins;
    ins.d0 = (dst_reg & 0x3Fu) | (0xFu << 16u) |
             (static_cast<uint32_t>(AluScalarOpcode::kRetainPrev) << 26u);
    ins.d1 = 0u;
    ins.d2 = (s0_reg & 0xFFu) | ((s1_reg & 0xFFu) << 8u) |
             (static_cast<uint32_t>(AluVectorOpcode::kAdd) << 24u) | (1u << 29u) | (1u << 30u);
    return ins;
  };

  constexpr uint32_t kExecChunks = 32u;  // 32 * 6 = 192 ALU instructions -> ~12 KiB HLSL.
  constexpr uint32_t kInstrsPerChunk = 6u;
  const uint32_t cf_triples = (kExecChunks + 1u + 1u) / 2u;  // +1 final export chunk, rounded up.
  std::vector<RawCf> cfs;
  cfs.reserve(kExecChunks + 1u);
  std::vector<RawInstr> body;
  body.reserve(kExecChunks * kInstrsPerChunk + 1u);

  for (uint32_t c = 0u; c < kExecChunks; ++c) {
    const uint32_t addr = cf_triples + static_cast<uint32_t>(body.size());
    cfs.push_back(MakeCfExec(addr, kInstrsPerChunk, 0u, false));
    for (uint32_t k = 0u; k < kInstrsPerChunk; ++k) {
      body.push_back(make_alu_add(1u, 1u, 0u));
    }
  }
  cfs.push_back(MakeCfExec(cf_triples + static_cast<uint32_t>(body.size()), 1u, 0u, true));
  body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u));

  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  doa4::native_render::XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 2u;
  const doa4::native_render::TranslatedHlslResult tr =
      doa4::native_render::TranslateXenosUcodeToHlsl(in);
  CHECK(tr.ok);
  CHECK(!tr.used_cf_state_machine);
  CHECK(tr.hlsl.size() >= 8192u);

  NativeShaderCache cache;
  cache.SetCacheDirectory({});
  std::vector<uint8_t> dxbc_fast;
  std::vector<uint8_t> dxbc_opt;
  std::string err;
  CHECK(cache.CompileHlslToDxbc(tr.hlsl, XenosShaderStage::kVertex, dxbc_fast, err, true));
  CHECK(dxbc_fast.size() >= 4u && std::memcmp(dxbc_fast.data(), "DXBC", 4u) == 0);
  CHECK(cache.CompileHlslToDxbc(tr.hlsl, XenosShaderStage::kVertex, dxbc_opt, err, false));
  CHECK(dxbc_opt.size() >= 4u && std::memcmp(dxbc_opt.data(), "DXBC", 4u) == 0);

  ParsedGuestShader parsed;
  parsed.stage = XenosShaderStage::kVertex;
  parsed.host_ucode_dwords = ucode;
  parsed.ucode_hash = ComputeSha256(ucode.data(), ucode.size() * sizeof(uint32_t));
  parsed.sq_program_cntl = 2u;
  const CompiledTier2Shader compiled = cache.GetOrCompile(parsed, nullptr, 0u, false, false, {});
  CHECK(compiled.ok);
  CHECK(compiled.dxbc == dxbc_fast);
}

void TestMidSizeAndTinyHlslCompileThreshold() {
  auto make_alu_add = [](uint32_t dst_reg, uint32_t s0_reg, uint32_t s1_reg) {
    RawInstr ins;
    ins.d0 = (dst_reg & 0x3Fu) | (0xFu << 16u) |
             (static_cast<uint32_t>(AluScalarOpcode::kRetainPrev) << 26u);
    ins.d1 = 0u;
    ins.d2 = (s0_reg & 0xFFu) | ((s1_reg & 0xFFu) << 8u) |
             (static_cast<uint32_t>(AluVectorOpcode::kAdd) << 24u) | (1u << 29u) | (1u << 30u);
    return ins;
  };
  auto build_straight_line_vs = [&](uint32_t exec_chunks, uint32_t instrs_per_chunk) {
    const uint32_t cf_triples = (exec_chunks + 1u + 1u) / 2u;
    std::vector<RawCf> cfs;
    cfs.reserve(exec_chunks + 1u);
    std::vector<RawInstr> body;
    body.reserve(exec_chunks * instrs_per_chunk + 1u);
    for (uint32_t c = 0u; c < exec_chunks; ++c) {
      const uint32_t addr = cf_triples + static_cast<uint32_t>(body.size());
      cfs.push_back(MakeCfExec(addr, instrs_per_chunk, 0u, false));
      for (uint32_t k = 0u; k < instrs_per_chunk; ++k) {
        body.push_back(make_alu_add(1u, 1u, 0u));
      }
    }
    cfs.push_back(MakeCfExec(cf_triples + static_cast<uint32_t>(body.size()), 1u, 0u, true));
    body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u));
    return BuildShader(cfs, body);
  };

  // 1) Mid-size straight-line VS (2048 <= hlsl.size() < 8192): must use fast SKIP_OPTIMIZATION.
  {
    const std::vector<uint32_t> ucode = build_straight_line_vs(8u, 6u);
    doa4::native_render::XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 2u;
    const doa4::native_render::TranslatedHlslResult tr =
        doa4::native_render::TranslateXenosUcodeToHlsl(in);
    CHECK(tr.ok);
    CHECK(!tr.used_cf_state_machine);
    CHECK(tr.hlsl.size() >= 2048u);
    CHECK(tr.hlsl.size() < 8192u);

    NativeShaderCache cache;
    cache.SetCacheDirectory({});
    std::vector<uint8_t> dxbc_fast;
    std::vector<uint8_t> dxbc_opt;
    std::string err;
    const auto t_opt0 = std::chrono::steady_clock::now();
    CHECK(cache.CompileHlslToDxbc(tr.hlsl, XenosShaderStage::kVertex, dxbc_opt, err, false));
    const double opt_ms =
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t_opt0)
            .count();
    const auto t_fast0 = std::chrono::steady_clock::now();
    CHECK(cache.CompileHlslToDxbc(tr.hlsl, XenosShaderStage::kVertex, dxbc_fast, err, true));
    const double fast_ms =
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t_fast0)
            .count();
    CHECK(dxbc_fast.size() >= 4u && std::memcmp(dxbc_fast.data(), "DXBC", 4u) == 0);
    CHECK(dxbc_opt.size() >= 4u && std::memcmp(dxbc_opt.data(), "DXBC", 4u) == 0);
    CHECK(dxbc_fast != dxbc_opt);
    std::printf("[fxc-bench] mid-size VS (%zu B HLSL): LEVEL1=%.2f ms, SKIP_OPT=%.2f ms\n",
                tr.hlsl.size(), opt_ms, fast_ms);

    ParsedGuestShader parsed;
    parsed.stage = XenosShaderStage::kVertex;
    parsed.host_ucode_dwords = ucode;
    parsed.ucode_hash = ComputeSha256(ucode.data(), ucode.size() * sizeof(uint32_t));
    parsed.sq_program_cntl = 2u;
    const CompiledTier2Shader compiled = cache.GetOrCompile(parsed, nullptr, 0u, false, false, {});
    CHECK(compiled.ok);
    CHECK(compiled.dxbc == dxbc_fast);
  }

  // 2) Tiny straight-line VS (< 2048 B HLSL): must still compile via LEVEL1.
  {
    const std::vector<uint32_t> ucode = build_straight_line_vs(1u, 3u);
    doa4::native_render::XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 2u;
    const doa4::native_render::TranslatedHlslResult tr =
        doa4::native_render::TranslateXenosUcodeToHlsl(in);
    CHECK(tr.ok);
    CHECK(!tr.used_cf_state_machine);
    CHECK(tr.hlsl.size() < 2048u);

    NativeShaderCache cache;
    cache.SetCacheDirectory({});
    std::vector<uint8_t> dxbc_fast;
    std::vector<uint8_t> dxbc_opt;
    std::string err;
    CHECK(cache.CompileHlslToDxbc(tr.hlsl, XenosShaderStage::kVertex, dxbc_fast, err, true));
    CHECK(cache.CompileHlslToDxbc(tr.hlsl, XenosShaderStage::kVertex, dxbc_opt, err, false));
    CHECK(dxbc_fast != dxbc_opt);

    ParsedGuestShader parsed;
    parsed.stage = XenosShaderStage::kVertex;
    parsed.host_ucode_dwords = ucode;
    parsed.ucode_hash = ComputeSha256(ucode.data(), ucode.size() * sizeof(uint32_t));
    parsed.sq_program_cntl = 2u;
    const CompiledTier2Shader compiled = cache.GetOrCompile(parsed, nullptr, 0u, false, false, {});
    CHECK(compiled.ok);
    CHECK(compiled.dxbc == dxbc_opt);
  }
}

ParsedGuestShader MakeDistinctSyntheticPs(uint32_t tf_slot) {
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 2u, MakeSeq({true, false}), true),
  };
  std::vector<RawInstr> body = {
      MakeTfetch2d(tf_slot, 0u, 1u, dst_xyzw),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  const std::vector<uint32_t> ps_ucode = BuildShader(cfs, body);
  const std::vector<uint32_t> ps_ins = {0x50u | (0u << 8u) | (0xFu << 12u)};
  const std::vector<uint8_t> ps_blob =
      BuildSyntheticPsContainer(ps_ucode, 0x00000200u, 0u, 0u, false, ps_ins);
  ParsedGuestShader ps_parsed;
  CHECK(ParseGuestShaderContainer(ps_blob.data(), ps_blob.size(), &ps_parsed));
  return ps_parsed;
}

void TestConcurrentGetOrCompileDeduplicatesSameKey() {
  const ParsedGuestShader ps_parsed = MakeDistinctSyntheticPs(0u);
  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const std::filesystem::path version_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion));

  NativeShaderCache cache;
  cache.SetCacheDirectory(tmp_root);

  constexpr size_t kThreads = 4u;
  std::barrier start_gate(static_cast<std::ptrdiff_t>(kThreads));
  std::vector<CompiledTier2Shader> results(kThreads);
  std::vector<std::thread> threads;
  threads.reserve(kThreads);
  for (size_t i = 0u; i < kThreads; ++i) {
    threads.emplace_back([&, i]() {
      start_gate.arrive_and_wait();
      results[i] = cache.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {});
    });
  }
  for (std::thread& t : threads) {
    t.join();
  }

  CHECK(cache.GetCompileCount() == 1u);
  for (size_t i = 0u; i < kThreads; ++i) {
    CHECK(results[i].ok);
    CHECK(!results[i].from_disk_cache);
    CHECK(results[i].dxbc.size() >= 4u && std::memcmp(results[i].dxbc.data(), "DXBC", 4u) == 0);
    if (i > 0u) {
      CHECK(results[i].dxbc == results[0].dxbc);
    }
  }

  size_t dxbc_files = 0u;
  size_t tmp_files = 0u;
  for (const auto& entry : std::filesystem::directory_iterator(version_dir, ec)) {
    const std::string name = entry.path().filename().string();
    if (name.find(".tmp.") != std::string::npos) {
      ++tmp_files;
    } else if (entry.path().extension() == ".dxbc") {
      ++dxbc_files;
    }
  }
  CHECK(dxbc_files == 1u);
  CHECK(tmp_files == 0u);

  NativeShaderCache fresh;
  fresh.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader loaded = fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {});
  CHECK(loaded.ok);
  CHECK(loaded.from_disk_cache);
  CHECK(loaded.dxbc == results[0].dxbc);
  CHECK(fresh.GetCompileCount() == 0u);

  std::filesystem::remove_all(tmp_root, ec);
}

void TestConcurrentGetOrCompileDistinctShadersParallel() {
  constexpr size_t kThreads = 4u;
  std::vector<ParsedGuestShader> shaders;
  shaders.reserve(kThreads);
  for (uint32_t i = 0u; i < kThreads; ++i) {
    shaders.push_back(MakeDistinctSyntheticPs(i));
  }

  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const std::filesystem::path version_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion));

  NativeShaderCache cache;
  cache.SetCacheDirectory(tmp_root);

  std::barrier start_gate(static_cast<std::ptrdiff_t>(kThreads));
  std::vector<CompiledTier2Shader> results(kThreads);
  std::vector<std::thread> threads;
  threads.reserve(kThreads);
  for (size_t i = 0u; i < kThreads; ++i) {
    threads.emplace_back([&, i]() {
      start_gate.arrive_and_wait();
      results[i] = cache.GetOrCompile(shaders[i], nullptr, 0u, false, false, {});
    });
  }
  for (std::thread& t : threads) {
    t.join();
  }

  CHECK(cache.GetCompileCount() == kThreads);
  for (size_t i = 0u; i < kThreads; ++i) {
    CHECK(results[i].ok);
    CHECK(!results[i].from_disk_cache);
    CHECK(results[i].dxbc.size() >= 4u && std::memcmp(results[i].dxbc.data(), "DXBC", 4u) == 0);
    CHECK(results[i].samplers.size() == 1u &&
          results[i].samplers[0].guest_slot == static_cast<uint8_t>(i));
  }

  size_t dxbc_files = 0u;
  size_t tmp_files = 0u;
  for (const auto& entry : std::filesystem::directory_iterator(version_dir, ec)) {
    const std::string name = entry.path().filename().string();
    if (name.find(".tmp.") != std::string::npos) {
      ++tmp_files;
    } else if (entry.path().extension() == ".dxbc") {
      ++dxbc_files;
    }
  }
  CHECK(dxbc_files == kThreads);
  CHECK(tmp_files == 0u);

  NativeShaderCache fresh;
  fresh.SetCacheDirectory(tmp_root);
  for (size_t i = 0u; i < kThreads; ++i) {
    const CompiledTier2Shader loaded = fresh.GetOrCompile(shaders[i], nullptr, 0u, false, false, {});
    CHECK(loaded.ok);
    CHECK(loaded.from_disk_cache);
    CHECK(loaded.dxbc == results[i].dxbc);
    CHECK(loaded.samplers.size() == 1u &&
          loaded.samplers[0].guest_slot == static_cast<uint8_t>(i));
  }
  CHECK(fresh.GetCompileCount() == 0u);

  std::filesystem::remove_all(tmp_root, ec);
}

uint32_t TestComputeCrc32(const uint8_t* data, size_t len, uint32_t seed = 0xFFFFFFFFu) noexcept {
  uint32_t crc = seed;
  for (size_t i = 0u; i < len; ++i) {
    crc ^= static_cast<uint32_t>(data[i]);
    for (uint32_t b = 0u; b < 8u; ++b) {
      const uint32_t mask = 0u - (crc & 1u);
      crc = (crc >> 1u) ^ (0xEDB88320u & mask);
    }
  }
  return crc;
}

void WriteLeU32(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0u] = static_cast<uint8_t>(v & 0xFFu);
  buf[off + 1u] = static_cast<uint8_t>((v >> 8u) & 0xFFu);
  buf[off + 2u] = static_cast<uint8_t>((v >> 16u) & 0xFFu);
  buf[off + 3u] = static_cast<uint8_t>((v >> 24u) & 0xFFu);
}

void PatchManifestCrc(std::vector<uint8_t>& raw) {
  if (raw.size() < 24u) {
    return;
  }
  const uint32_t payload_sz = static_cast<uint32_t>(raw.size() - 24u);
  WriteLeU32(raw, 16u, payload_sz);
  uint32_t crc = TestComputeCrc32(raw.data(), 20u);
  crc = TestComputeCrc32(raw.data() + 24u, payload_sz, crc);
  WriteLeU32(raw, 20u, ~crc);
}

bool WriteRawFile(const std::filesystem::path& path, const std::vector<uint8_t>& data) {
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  if (!ofs.is_open()) {
    return false;
  }
  if (!data.empty()) {
    ofs.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
  }
  return ofs.good();
}

bool ReadRawFile(const std::filesystem::path& path, std::vector<uint8_t>& out) {
  std::ifstream ifs(path, std::ios::binary | std::ios::ate);
  if (!ifs.is_open()) {
    return false;
  }
  const std::streamoff sz = ifs.tellg();
  if (sz < 0) {
    return false;
  }
  out.resize(static_cast<size_t>(sz));
  ifs.seekg(0, std::ios::beg);
  if (sz > 0) {
    ifs.read(reinterpret_cast<char*>(out.data()), sz);
  }
  return ifs.good();
}

void TestShaderVariantManifestRoundtripAndGuards() {
  CHECK(kMaxVariantManifestEntries == 8192u);
  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);
  const std::filesystem::path manifest_path = tmp_root / "variants.bin";

  // Missing file fails without modifying out_entries.
  ShaderVariantManifestEntry sentinel{};
  sentinel.ucode_hash = ComputeSha256("sentinel", 8u);
  sentinel.force_positional_interp = true;
  std::vector<ShaderVariantManifestEntry> loaded = {sentinel};
  CHECK(!LoadShaderVariantManifest(manifest_path, loaded));
  CHECK(loaded.size() == 1u && loaded[0] == sentinel);

  // Empty path rejected on save.
  CHECK(!SaveShaderVariantManifest({}, std::span<const ShaderVariantManifestEntry>{}));

  // Empty manifest round-trip clears existing out_entries.
  CHECK(SaveShaderVariantManifest(manifest_path,
                                  std::span<const ShaderVariantManifestEntry>{}));
  CHECK(LoadShaderVariantManifest(manifest_path, loaded));
  CHECK(loaded.empty());

  // Single VS entry without decl.
  ShaderVariantManifestEntry e0{};
  e0.ucode_hash = ComputeSha256("vs_zero", 7u);
  e0.has_decl = false;
  e0.force_positional_interp = true;
  e0.filter_vs_to_ps_semantics = false;
  CHECK(SaveShaderVariantManifest(manifest_path, std::span<const ShaderVariantManifestEntry>(&e0, 1u)));
  loaded.clear();
  CHECK(LoadShaderVariantManifest(manifest_path, loaded));
  CHECK(loaded.size() == 1u);
  CHECK(loaded[0] == e0);

  // Verify exact "D4VM" magic on disk.
  std::vector<uint8_t> raw_single;
  CHECK(ReadRawFile(manifest_path, raw_single));
  CHECK(raw_single.size() >= 24u);
  CHECK(std::memcmp(raw_single.data(), "D4VM", 4u) == 0);

  // Multiple VS entries with/without decls, semantic lists, and duplicate/unnormalized inputs.
  ShaderVariantManifestEntry e1{};
  e1.ucode_hash = ComputeSha256("vs_one", 6u);
  e1.has_decl = true;
  e1.decl.element_count = 2u;
  e1.decl.elements[0] = GuestVertexElement{0u, 0u, 0x2C23A6u, 0u, 0u, 0u};
  e1.decl.elements[1] = GuestVertexElement{2u, 16u, 0x001A22u, 1u, 5u, 1u};
  e1.decl.stream_strides_dwords[0] = 8u;
  e1.decl.stream_strides_dwords[2] = 6u;
  e1.force_positional_interp = false;
  e1.filter_vs_to_ps_semantics = true;
  e1.ps_required_semantics = {0x52u, 0x50u, 0x52u, 0x10u};

  ShaderVariantManifestEntry e1_dup = e1;
  e1_dup.ps_required_semantics = {0x10u, 0x50u, 0x52u};
  // Dirty unused element slot beyond element_count must canonicalize to equal e1.
  e1_dup.decl.elements[5] = GuestVertexElement{9u, 99u, 0xDEADBEEFu, 3u, 4u, 7u};

  ShaderVariantManifestEntry e0_dup = e0;
  // Dirty decl when has_decl == false and dirty semantics when filter == false must canonicalize.
  e0_dup.decl.element_count = 3u;
  e0_dup.decl.stream_strides_dwords[1] = 12u;
  e0_dup.ps_required_semantics = {0x99u};

  ShaderVariantManifestEntry e2{};
  e2.ucode_hash = e1.ucode_hash;  // Same VS, different decl + depth-only empty semantic list.
  e2.has_decl = true;
  e2.decl.element_count = 1u;
  e2.decl.elements[0] = GuestVertexElement{0u, 4u, 0x2C23A6u, 0u, 0u, 0u};
  e2.decl.stream_strides_dwords[0] = 4u;
  e2.force_positional_interp = false;
  e2.filter_vs_to_ps_semantics = true;
  e2.ps_required_semantics = {};

  const std::vector<ShaderVariantManifestEntry> multi_in = {e0, e1, e1_dup, e0_dup, e2, e2};
  CHECK(SaveShaderVariantManifest(manifest_path, multi_in));

  // Verify no leftover .tmp.* files after atomic overwrite.
  size_t tmp_files = 0u;
  for (const auto& entry : std::filesystem::directory_iterator(tmp_root, ec)) {
    if (entry.path().filename().string().find(".tmp.") != std::string::npos) {
      ++tmp_files;
    }
  }
  CHECK(tmp_files == 0u);

  loaded.clear();
  CHECK(LoadShaderVariantManifest(manifest_path, loaded));
  CHECK(loaded.size() == 3u);
  if (loaded.size() == 3u) {
    CHECK(loaded[0] == e0);
    ShaderVariantManifestEntry e1_expected = e1;
    e1_expected.ps_required_semantics = {0x10u, 0x50u, 0x52u};
    CHECK(loaded[1] == e1_expected);
    CHECK(loaded[2] == e2);
  }

  // Save rejects invalid oversized element_count / semantic list.
  {
    ShaderVariantManifestEntry bad_elem = e1;
    bad_elem.decl.element_count = 33u;
    CHECK(!SaveShaderVariantManifest(manifest_path,
                                     std::span<const ShaderVariantManifestEntry>(&bad_elem, 1u)));
  }
  {
    ShaderVariantManifestEntry bad_sem = e1;
    bad_sem.ps_required_semantics.clear();
    for (uint8_t i = 0u; i < 33u; ++i) {
      bad_sem.ps_required_semantics.push_back(i);
    }
    CHECK(!SaveShaderVariantManifest(manifest_path,
                                     std::span<const ShaderVariantManifestEntry>(&bad_sem, 1u)));
  }

  // Capture valid multi-entry file bytes for targeted corruption tests.
  std::vector<uint8_t> valid_raw;
  CHECK(ReadRawFile(manifest_path, valid_raw));
  CHECK(valid_raw.size() > 24u);

  const std::filesystem::path bad_path = tmp_root / "bad_variants.bin";
  auto expect_load_fail = [&](const std::vector<uint8_t>& bytes) {
    CHECK(WriteRawFile(bad_path, bytes));
    std::vector<ShaderVariantManifestEntry> guard = {sentinel};
    CHECK(!LoadShaderVariantManifest(bad_path, guard));
    CHECK(guard.size() == 1u && guard[0] == sentinel);
  };

  // Truncated header / empty file.
  expect_load_fail({});
  expect_load_fail(std::vector<uint8_t>(valid_raw.begin(), valid_raw.begin() + 23));

  // Bad magic (with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[3] = 'X';
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Wrong format version (with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU32(bad, 4u, 99u);
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Wrong kTranslatorVersion (with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU32(bad, 8u, kTranslatorVersion + 1u);
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Corrupted payload byte (CRC mismatch).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad.back() ^= 0x5Au;
    expect_load_fail(bad);
  }

  // Truncated payload (without and with recomputed CRC).
  {
    std::vector<uint8_t> bad(valid_raw.begin(), valid_raw.end() - 1);
    expect_load_fail(bad);
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Trailing garbage byte (with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad.push_back(0x00u);
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Oversized entry_count (> kMaxVariantManifestEntries, with recomputed CRC).
  {
    std::vector<uint8_t> bad = raw_single;
    WriteLeU32(bad, 12u, kMaxVariantManifestEntries + 1u);
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Oversized element_count (> 32) inside a single-entry manifest with matching size & CRC.
  {
    std::vector<uint8_t> bad(24u + 32u + 4u + 16u + 33u * 11u, 0u);
    std::memcpy(bad.data(), "D4VM", 4u);
    WriteLeU32(bad, 4u, 1u);
    WriteLeU32(bad, 8u, kTranslatorVersion);
    WriteLeU32(bad, 12u, 1u);
    bad[24u + 32u + 0u] = 0x01u;  // has_decl = true
    bad[24u + 32u + 1u] = 33u;    // elem_count = 33 (> 32)
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Oversized ps_required_semantics (> 32) with matching size & CRC.
  {
    std::vector<uint8_t> bad(24u + 32u + 4u + 33u, 0u);
    std::memcpy(bad.data(), "D4VM", 4u);
    WriteLeU32(bad, 4u, 1u);
    WriteLeU32(bad, 8u, kTranslatorVersion);
    WriteLeU32(bad, 12u, 1u);
    bad[24u + 32u + 0u] = 0x04u;  // filter_vs_to_ps_semantics = true
    bad[24u + 32u + 2u] = 33u;    // sem_count = 33 (> 32)
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Unknown flags bits rejected (with recomputed CRC).
  {
    std::vector<uint8_t> bad = raw_single;
    bad[24u + 32u + 0u] |= 0x80u;
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Nonzero elem_count when has_decl == false rejected (with recomputed CRC).
  {
    std::vector<uint8_t> bad = raw_single;
    bad[24u + 32u + 1u] = 1u;
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Nonzero sem_count when filter_vs_to_ps_semantics == false rejected (with recomputed CRC).
  {
    std::vector<uint8_t> bad = raw_single;
    bad[24u + 32u + 2u] = 1u;
    bad.push_back(0x50u);
    PatchManifestCrc(bad);
    expect_load_fail(bad);
  }

  // Save caps unique entries at kMaxVariantManifestEntries (8192) cleanly.
  {
    std::vector<ShaderVariantManifestEntry> many;
    many.reserve(kMaxVariantManifestEntries + 5u);
    for (uint32_t i = 0u; i < kMaxVariantManifestEntries + 5u; ++i) {
      ShaderVariantManifestEntry e{};
      e.ucode_hash = ComputeSha256(&i, sizeof(i));
      e.force_positional_interp = (i & 1u) != 0u;
      many.push_back(e);
    }
    const std::filesystem::path cap_path = tmp_root / "cap_variants.bin";
    CHECK(SaveShaderVariantManifest(cap_path, many));
    std::vector<ShaderVariantManifestEntry> cap_loaded;
    CHECK(LoadShaderVariantManifest(cap_path, cap_loaded));
    CHECK(cap_loaded.size() == kMaxVariantManifestEntries);
  }

  // End-to-end check: a manifest entry saved to GetCacheDirectory()/variants.bin reproduces
  // the exact disk-cache key in a fresh NativeShaderCache with 0 compiles.
  {
    const std::vector<uint32_t> vs_ucode = BuildSyntheticVsUcode();
    const std::vector<uint32_t> vs_outs = {0x50u | (0u << 8u) | (0xFu << 12u)};
    const std::vector<uint8_t> vs_blob =
        BuildSyntheticVsContainer(vs_ucode, 0x00000003u, 0u, false, 1u, 5u, 0u, vs_outs);
    ParsedGuestShader vs_parsed;
    CHECK(ParseGuestShaderContainer(vs_blob.data(), vs_blob.size(), &vs_parsed));

    GuestVertexDeclKey decl{};
    decl.element_count = 1u;
    decl.elements[0] = GuestVertexElement{2u, 16u, 0x2C23A6u, 0u, 5u, 0u};
    decl.stream_strides_dwords[2] = 6u;

    const std::filesystem::path e2e_root = tmp_root / "e2e_cache";
    NativeShaderCache cache1;
    cache1.SetCacheDirectory(e2e_root);
    const std::filesystem::path version_dir = cache1.GetCacheDirectory();
    CHECK(!version_dir.empty());

    const std::vector<uint8_t> req_sems = {0x50u};
    const CompiledTier2Shader vs1 =
        cache1.GetOrCompile(vs_parsed, &decl, 0u, false, true, req_sems);
    CHECK(vs1.ok);
    CHECK(!vs1.from_disk_cache);

    ShaderVariantManifestEntry rec{};
    rec.ucode_hash = vs_parsed.ucode_hash;
    rec.decl = decl;
    rec.has_decl = true;
    rec.force_positional_interp = false;
    rec.filter_vs_to_ps_semantics = true;
    rec.ps_required_semantics = req_sems;
    const std::filesystem::path vbin = version_dir / "variants.bin";
    CHECK(SaveShaderVariantManifest(vbin, std::span<const ShaderVariantManifestEntry>(&rec, 1u)));

    std::vector<ShaderVariantManifestEntry> reloaded;
    CHECK(LoadShaderVariantManifest(vbin, reloaded));
    CHECK(reloaded.size() == 1u);

    NativeShaderCache cache2;
    cache2.SetCacheDirectory(e2e_root);
    const ShaderVariantManifestEntry& entry = reloaded[0];
    const CompiledTier2Shader vs2 = cache2.GetOrCompile(
        vs_parsed, entry.has_decl ? &entry.decl : nullptr, 0u, entry.force_positional_interp,
        entry.filter_vs_to_ps_semantics, entry.ps_required_semantics);
    CHECK(vs2.ok);
    CHECK(vs2.from_disk_cache);
    CHECK(cache2.GetCompileCount() == 0u);
    CHECK(vs2.dxbc == vs1.dxbc);
  }

  std::filesystem::remove_all(tmp_root, ec);
}

void PatchD4scCrc(std::vector<uint8_t>& raw) {
  if (raw.size() < 16u) {
    return;
  }
  const uint32_t payload_sz = static_cast<uint32_t>(raw.size() - 16u);
  WriteLeU32(raw, 8u, payload_sz);
  uint32_t crc = TestComputeCrc32(raw.data(), 12u);
  crc = TestComputeCrc32(raw.data() + 16u, payload_sz, crc);
  WriteLeU32(raw, 12u, ~crc);
}

void WriteLeU16(std::vector<uint8_t>& buf, size_t off, uint16_t v) {
  buf[off + 0u] = static_cast<uint8_t>(v & 0xFFu);
  buf[off + 1u] = static_cast<uint8_t>((v >> 8u) & 0xFFu);
}

uint32_t ReadTestLeU32(const std::vector<uint8_t>& buf, size_t off) {
  return static_cast<uint32_t>(buf[off + 0u]) |
         (static_cast<uint32_t>(buf[off + 1u]) << 8u) |
         (static_cast<uint32_t>(buf[off + 2u]) << 16u) |
         (static_cast<uint32_t>(buf[off + 3u]) << 24u);
}

uint16_t ReadTestLeU16(const std::vector<uint8_t>& buf, size_t off) {
  return static_cast<uint16_t>(static_cast<uint32_t>(buf[off + 0u]) |
                               (static_cast<uint32_t>(buf[off + 1u]) << 8u));
}

void TestD4scV9ConstRangesRoundTripAndStaleRejection() {
  CHECK(kTranslatorVersion == 11u);

  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  auto make_alu_c_add = [](uint32_t dst_reg, uint32_t src_temp, uint32_t const_reg) {
    RawInstr ins;
    ins.d0 = (dst_reg & 0x3Fu) | (0xFu << 16u) |
             (static_cast<uint32_t>(AluScalarOpcode::kRetainPrev) << 26u);
    ins.d1 = 0u;
    ins.d2 = (src_temp & 0xFFu) | ((const_reg & 0xFFu) << 8u) |
             (static_cast<uint32_t>(AluVectorOpcode::kAdd) << 24u) | (1u << 31u);
    return ins;
  };
  // Body: vfetch vf95 -> r0, add r1 = r0 + c[0..3], add r1 = r1 + c[200], export oPos, export o0.
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 6u, MakeSeq({true, false, false, false, false, false}), false),
      MakeCfExec(7u, 2u, MakeSeq({false, false}), true),
  };
  std::vector<RawInstr> body = {
      MakeVfetch(95u, 0u, 0u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, 8u, 0),
      make_alu_c_add(1u, 0u, 0u),
      make_alu_c_add(1u, 1u, 1u),
      make_alu_c_add(1u, 1u, 2u),
      make_alu_c_add(1u, 1u, 3u),
      make_alu_c_add(1u, 1u, 200u),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator0), 0xFu, 1u),
  };
  const std::vector<uint32_t> vs_ucode = BuildShader(cfs, body);
  const std::vector<uint32_t> vs_outs = {0x50u | (0u << 8u) | (0xFu << 12u)};
  const std::vector<uint8_t> vs_blob =
      BuildSyntheticVsContainer(vs_ucode, 0x00000003u, 0u, false, 1u, 5u, 0u, vs_outs);
  ParsedGuestShader vs_parsed;
  CHECK(ParseGuestShaderContainer(vs_blob.data(), vs_blob.size(), &vs_parsed));

  const std::vector<XenosConstSlotRange> expected_ranges = {{0u, 4u}, {200u, 1u}};
  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const std::filesystem::path v9_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion));
  const std::filesystem::path v8_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion - 1u));
  std::filesystem::create_directories(v8_dir, ec);

  // Compile and persist into v9/.
  NativeShaderCache cache1;
  cache1.SetCacheDirectory(tmp_root);
  CHECK(cache1.GetCacheDirectory() == v9_dir);
  const CompiledTier2Shader vs1 = cache1.GetOrCompile(vs_parsed, nullptr, 0u, false, false, {});
  CHECK(vs1.ok);
  CHECK(!vs1.from_disk_cache);
  CHECK(vs1.const_ranges == expected_ranges);

  // Fresh cache instance reloads const_ranges + DXBC from v9/ with zero compiles.
  NativeShaderCache cache2;
  cache2.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader vs2 = cache2.GetOrCompile(vs_parsed, nullptr, 0u, false, false, {});
  CHECK(vs2.ok);
  CHECK(vs2.from_disk_cache);
  CHECK(cache2.GetCompileCount() == 0u);
  CHECK(vs2.dxbc == vs1.dxbc);
  CHECK(vs2.const_ranges == expected_ranges);

  // Locate the persisted v9 .dxbc file.
  std::filesystem::path d4sc_path;
  for (const auto& entry : std::filesystem::directory_iterator(v9_dir, ec)) {
    if (entry.path().extension() == ".dxbc") {
      d4sc_path = entry.path();
      break;
    }
  }
  CHECK(!d4sc_path.empty());

  std::vector<uint8_t> valid_raw;
  CHECK(ReadRawFile(d4sc_path, valid_raw));
  // Header(16) + flags(8) + counts(12) + samplers(4+0) + vfetch(4+2) + semantics(4+1) = 51.
  const size_t range_count_off = 51u;
  CHECK(valid_raw.size() > range_count_off + 4u + 8u + 8u);
  CHECK(ReadTestLeU32(valid_raw, range_count_off) == 2u);
  CHECK(ReadTestLeU16(valid_raw, range_count_off + 4u) == 0u);
  CHECK(ReadTestLeU16(valid_raw, range_count_off + 6u) == 4u);
  CHECK(ReadTestLeU16(valid_raw, range_count_off + 8u) == 200u);
  CHECK(ReadTestLeU16(valid_raw, range_count_off + 10u) == 1u);
  const size_t dxbc_len_off = range_count_off + 4u + 8u;
  CHECK(std::memcmp(valid_raw.data() + dxbc_len_off + 4u, "DXBC", 4u) == 0);

  // Placing the valid file under v8/ must never be read when cache runs on v9/.
  const std::filesystem::path v8_copy = v8_dir / d4sc_path.filename();
  CHECK(WriteRawFile(v8_copy, valid_raw));

  auto expect_rejected_and_recompiled = [&](const std::vector<uint8_t>& bad_bytes) {
    CHECK(WriteRawFile(d4sc_path, bad_bytes));
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res = fresh.GetOrCompile(vs_parsed, nullptr, 0u, false, false, {});
    CHECK(res.ok);
    CHECK(!res.from_disk_cache);
    CHECK(fresh.GetCompileCount() >= 1u);
    CHECK(res.dxbc == vs1.dxbc);
    CHECK(res.const_ranges == expected_ranges);
  };

  // 1) Truncated D4SC file (cut inside header and cut inside const_ranges).
  expect_rejected_and_recompiled(std::vector<uint8_t>(valid_raw.begin(), valid_raw.begin() + 10));
  {
    std::vector<uint8_t> bad(valid_raw.begin(), valid_raw.begin() + range_count_off + 6u);
    PatchD4scCrc(bad);
    expect_rejected_and_recompiled(bad);
  }

  // 2) Corrupted payload byte (CRC mismatch).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[range_count_off + 8u] ^= 0xFFu;
    expect_rejected_and_recompiled(bad);
  }

  // 3) Old D4SC version (kTranslatorVersion == 8u) with valid CRC.
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU32(bad, 4u, 8u);
    PatchD4scCrc(bad);
    expect_rejected_and_recompiled(bad);
  }

  // 4) Oversized const_ranges count (257 > 256) with valid size & CRC.
  {
    std::vector<uint8_t> bad(valid_raw.begin(), valid_raw.begin() + range_count_off);
    auto push_u32 = [&](uint32_t v) {
      bad.push_back(static_cast<uint8_t>(v & 0xFFu));
      bad.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
      bad.push_back(static_cast<uint8_t>((v >> 16u) & 0xFFu));
      bad.push_back(static_cast<uint8_t>((v >> 24u) & 0xFFu));
    };
    push_u32(257u);
    for (uint32_t i = 0u; i < 257u; ++i) {
      bad.push_back(static_cast<uint8_t>(i & 0xFFu));
      bad.push_back(0u);
      bad.push_back(1u);
      bad.push_back(0u);
    }
    bad.insert(bad.end(), valid_raw.begin() + dxbc_len_off, valid_raw.end());
    PatchD4scCrc(bad);
    expect_rejected_and_recompiled(bad);
  }

  // 5) Out-of-bounds range (guest_start + count = 250 + 10 = 260 > 256) with valid CRC.
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU16(bad, range_count_off + 8u, 250u);
    WriteLeU16(bad, range_count_off + 10u, 10u);
    PatchD4scCrc(bad);
    expect_rejected_and_recompiled(bad);
  }

  // 6) Sum of range counts > 256 ({0, 200}, {100, 100} -> sum 300 > 256) with valid CRC.
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU16(bad, range_count_off + 4u, 0u);
    WriteLeU16(bad, range_count_off + 6u, 200u);
    WriteLeU16(bad, range_count_off + 8u, 100u);
    WriteLeU16(bad, range_count_off + 10u, 100u);
    PatchD4scCrc(bad);
    expect_rejected_and_recompiled(bad);
  }

  // 7) Zero-count range ({0, 0}) with valid CRC.
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU16(bad, range_count_off + 4u, 0u);
    WriteLeU16(bad, range_count_off + 6u, 0u);
    PatchD4scCrc(bad);
    expect_rejected_and_recompiled(bad);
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

void TestTier1OverrideShaderRegistry() {
  using doa4::native_render::LookupTier1OverrideShader;
  using doa4::native_render::Tier1OverrideMatchInput;
  using doa4::native_render::Tier1OverrideShader;

  struct ExpectedEntry {
    const char* hex;
    XenosShaderStage stage;
    uint32_t samplers;
    uint32_t vfetch;
    std::vector<XenosConstSlotRange> const_ranges;
    std::vector<uint8_t> semantic_ids;
  };
  const std::vector<ExpectedEntry> kExpected = {
      {"0e9e3ededed39615458d428409e39af210f1abd6501217fde5539a602817f524",
       XenosShaderStage::kPixel,
       1u,
       0u,
       {{26u, 3u}},
       {80u, 81u, 82u, 83u, 84u, 85u}},
      {"05be24e372742bf5785cbcb90533cece54c204c4e2a8c55c8325f0b2ae73abf3",
       XenosShaderStage::kPixel,
       1u,
       0u,
       {{20u, 1u}, {22u, 1u}, {255u, 1u}},
       {80u, 81u, 82u, 83u, 84u, 85u, 86u, 87u}},
      {"6810b0708ffe6543127e4704057fd473e9ba9040fafdb00bc26636b068fb93e2",
       XenosShaderStage::kPixel,
       1u,
       0u,
       {{21u, 2u}, {255u, 1u}},
       {80u, 81u, 82u, 83u, 84u, 85u, 86u, 87u}},
      {"28249c6ee96e51d5ec806edaf6b10c4a557b6d812b82c980734fcc7f8dd9fc8e",
       XenosShaderStage::kPixel,
       3u,
       0u,
       {{27u, 1u}, {29u, 2u}, {254u, 2u}},
       {80u}},
      {"62c3ae9df9ddcf8b8fae7f5ef3d051d70c61fcba83616c8fc3c3f585039897a6",
       XenosShaderStage::kPixel,
       1u,
       0u,
       {},
       {80u}},
      {"71029c6b0f18d403c95a26b08f51d1e821ed6cb2eeb02bd075192870b5564c10",
       XenosShaderStage::kPixel,
       1u,
       0u,
       {{29u, 2u}},
       {80u}},
  };

  // Verify zero duplicate hashes and valid metadata/bytecode for every registered Tier 1 shader.
  std::vector<Sha256Digest> seen;
  for (const ExpectedEntry& exp : kExpected) {
    const Sha256Digest hash = ParseHexDigest32(exp.hex);
    for (const Sha256Digest& prev : seen) {
      CHECK(!(prev == hash));
    }
    seen.push_back(hash);

    Tier1OverrideMatchInput in{};
    in.stage = exp.stage;
    in.ucode_hash = hash;
    in.force_positional_interp = false;
    in.has_decl = false;
    in.expected_samplers = exp.samplers;
    in.expected_vfetch_buffers = exp.vfetch;
    in.expected_semantic_ids = exp.semantic_ids;

    Tier1OverrideShader out{};
    CHECK(LookupTier1OverrideShader(in, &out));
    CHECK(out.name != nullptr && out.name[0] != '\0');
    CHECK(out.const_ranges == exp.const_ranges);
    CHECK(out.samplers.size() == exp.samplers);
    CHECK(out.vfetch_buffers.size() == exp.vfetch);
    CHECK(out.const_vec4_count >= 16u && out.const_vec4_count <= 256u);
    CHECK(out.bytecode.num_samplers == exp.samplers);
    CHECK(out.bytecode.num_uniform_buffers == 2u);
    uint32_t packed_sum = 0u;
    for (const XenosConstSlotRange& r : out.const_ranges) {
      CHECK(r.count > 0u);
      CHECK(static_cast<uint32_t>(r.guest_start) + static_cast<uint32_t>(r.count) <= 256u);
      packed_sum += static_cast<uint32_t>(r.count);
    }
    CHECK(packed_sum <= out.const_vec4_count);
    CHECK(packed_sum <= 16u);
    CHECK(out.semantic_ids == exp.semantic_ids);
#ifdef _WIN32
    CHECK(out.bytecode.data != nullptr);
    CHECK(out.bytecode.size >= 4u);
    CHECK(std::memcmp(out.bytecode.data, "DXBC", 4u) == 0);
#endif

#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    Tier1OverrideMatchInput spv_in = in;
    spv_in.format = doa4::native_render::ShaderFormatKind::kSpirv;
    Tier1OverrideShader spv_out{};
    CHECK(LookupTier1OverrideShader(spv_in, &spv_out));
    CHECK(spv_out.name != nullptr && std::strcmp(spv_out.name, out.name) == 0);
    CHECK(spv_out.bytecode.num_samplers == out.bytecode.num_samplers);
    CHECK(spv_out.bytecode.num_uniform_buffers == out.bytecode.num_uniform_buffers);
    CHECK(spv_out.const_ranges == out.const_ranges);
    CHECK(spv_out.semantic_ids == out.semantic_ids);
    static constexpr uint8_t kSpirvMagic[4] = {0x03u, 0x02u, 0x23u, 0x07u};
    CHECK(spv_out.bytecode.data != nullptr);
    CHECK(spv_out.bytecode.size >= 20u);
    CHECK((spv_out.bytecode.size % 4u) == 0u);
    CHECK(std::memcmp(spv_out.bytecode.data, kSpirvMagic, 4u) == 0);
#endif

#if DOA4_NATIVE_HAVE_MSL_SHADERS
    Tier1OverrideMatchInput msl_in = in;
    msl_in.format = doa4::native_render::ShaderFormatKind::kMsl;
    Tier1OverrideShader msl_out{};
    CHECK(LookupTier1OverrideShader(msl_in, &msl_out));
    CHECK(msl_out.name != nullptr && std::strcmp(msl_out.name, out.name) == 0);
    CHECK(msl_out.bytecode.num_samplers == out.bytecode.num_samplers);
    CHECK(msl_out.bytecode.num_uniform_buffers == out.bytecode.num_uniform_buffers);
    CHECK(msl_out.const_ranges == out.const_ranges);
    CHECK(msl_out.semantic_ids == out.semantic_ids);
    CHECK(msl_out.bytecode.data != nullptr);
    CHECK(msl_out.bytecode.size > 0u);
    CHECK(IsValidMslPayload(msl_out.bytecode.data, msl_out.bytecode.size));
#endif
  }

  // Null out pointer is rejected safely.
  {
    Tier1OverrideMatchInput valid{};
    valid.stage = XenosShaderStage::kPixel;
    valid.ucode_hash = ParseHexDigest32(kExpected[0].hex);
    valid.force_positional_interp = false;
    valid.has_decl = false;
    valid.expected_samplers = 1u;
    valid.expected_vfetch_buffers = 0u;
    valid.expected_semantic_ids = kExpected[0].semantic_ids;
    CHECK(!LookupTier1OverrideShader(valid, nullptr));
  }

  // RF-3 signature-drift rejections must return false and leave *out completely untouched.
  auto check_rejected_leaves_sentinel = [](const Tier1OverrideMatchInput& bad_in) {
    Tier1OverrideShader sentinel{};
    sentinel.const_vec4_count = 112u;
    sentinel.const_ranges = {{7u, 3u}};
    sentinel.samplers = {{9u, 0u, 1u}};
    sentinel.vfetch_buffers = {{95u, 0u}};
    sentinel.semantic_ids = {99u};
    sentinel.writes_depth = true;
    sentinel.uses_discard = true;
    sentinel.uses_param_gen = true;
    sentinel.param_gen_pos = 5u;
    sentinel.bytecode.size = 1234u;
    sentinel.bytecode.num_samplers = 7u;
    sentinel.bytecode.num_uniform_buffers = 9u;
    sentinel.name = "sentinel_untouched";

    CHECK(!LookupTier1OverrideShader(bad_in, &sentinel));
    CHECK(sentinel.const_vec4_count == 112u);
    CHECK(sentinel.const_ranges.size() == 1u && sentinel.const_ranges[0].guest_start == 7u &&
          sentinel.const_ranges[0].count == 3u);
    CHECK(sentinel.samplers.size() == 1u && sentinel.samplers[0].guest_slot == 9u);
    CHECK(sentinel.vfetch_buffers.size() == 1u && sentinel.vfetch_buffers[0].vf_slot == 95u);
    CHECK(sentinel.semantic_ids.size() == 1u && sentinel.semantic_ids[0] == 99u);
    CHECK(sentinel.writes_depth);
    CHECK(sentinel.uses_discard);
    CHECK(sentinel.uses_param_gen);
    CHECK(sentinel.param_gen_pos == 5u);
    CHECK(sentinel.bytecode.size == 1234u);
    CHECK(sentinel.bytecode.num_samplers == 7u);
    CHECK(sentinel.bytecode.num_uniform_buffers == 9u);
    CHECK(std::strcmp(sentinel.name, "sentinel_untouched") == 0);
  };

  Tier1OverrideMatchInput base{};
  base.stage = XenosShaderStage::kPixel;
  base.ucode_hash = ParseHexDigest32(kExpected[0].hex);
  base.force_positional_interp = false;
  base.has_decl = false;
  base.expected_samplers = 1u;
  base.expected_vfetch_buffers = 0u;
  base.expected_semantic_ids = kExpected[0].semantic_ids;

  {
    Tier1OverrideMatchInput bad = base;
    bad.stage = XenosShaderStage::kVertex;
    check_rejected_leaves_sentinel(bad);
  }
  {
    Tier1OverrideMatchInput bad = base;
    bad.force_positional_interp = true;
    check_rejected_leaves_sentinel(bad);
  }
  {
    Tier1OverrideMatchInput bad = base;
    bad.has_decl = true;
    check_rejected_leaves_sentinel(bad);
  }
  {
    Tier1OverrideMatchInput bad = base;
    bad.expected_samplers = 2u;
    check_rejected_leaves_sentinel(bad);
  }
  {
    Tier1OverrideMatchInput bad = base;
    bad.expected_samplers = 0u;
    check_rejected_leaves_sentinel(bad);
  }
  {
    Tier1OverrideMatchInput bad = base;
    bad.expected_vfetch_buffers = 1u;
    check_rejected_leaves_sentinel(bad);
  }
  {
    Tier1OverrideMatchInput bad = base;
    std::memset(bad.ucode_hash.bytes, 0xAB, sizeof(bad.ucode_hash.bytes));
    check_rejected_leaves_sentinel(bad);
  }
  {
    Tier1OverrideMatchInput bad{};
    bad.stage = XenosShaderStage::kPixel;
    bad.ucode_hash = ParseHexDigest32(kExpected[3].hex);  // DoF composite expects 3 samplers.
    bad.expected_samplers = 1u;
    bad.expected_semantic_ids = kExpected[3].semantic_ids;
    check_rejected_leaves_sentinel(bad);
  }
  {
    Tier1OverrideMatchInput bad = base;
    bad.expected_semantic_ids = {};
    check_rejected_leaves_sentinel(bad);
  }
  {
    const uint8_t missing_one[] = {80u, 81u, 82u, 83u, 84u};
    Tier1OverrideMatchInput bad = base;
    bad.expected_semantic_ids = missing_one;
    check_rejected_leaves_sentinel(bad);
  }
  {
    const uint8_t extra_one[] = {80u, 81u, 82u, 83u, 84u, 85u, 86u};
    Tier1OverrideMatchInput bad = base;
    bad.expected_semantic_ids = extra_one;
    check_rejected_leaves_sentinel(bad);
  }
  {
    const uint8_t wrong_id[] = {80u, 81u, 82u, 83u, 84u, 86u};
    Tier1OverrideMatchInput bad = base;
    bad.expected_semantic_ids = wrong_id;
    check_rejected_leaves_sentinel(bad);
  }
  {
    const uint8_t unsorted[] = {85u, 81u, 82u, 83u, 84u, 80u};
    Tier1OverrideMatchInput bad = base;
    bad.expected_semantic_ids = unsorted;
    check_rejected_leaves_sentinel(bad);
  }
  {
    const uint8_t wrong_dof[] = {81u};
    Tier1OverrideMatchInput bad{};
    bad.stage = XenosShaderStage::kPixel;
    bad.ucode_hash = ParseHexDigest32(kExpected[3].hex);
    bad.expected_samplers = 3u;
    bad.expected_semantic_ids = wrong_dof;
    check_rejected_leaves_sentinel(bad);
  }

  // LookupTier1OverrideByHash: exact stage + hash lookup for prewarm manifest recipes.
  using doa4::native_render::LookupTier1OverrideByHash;
  for (const ExpectedEntry& exp : kExpected) {
    const Sha256Digest hash = ParseHexDigest32(exp.hex);
#ifdef _WIN32
    {
      Tier1OverrideShader by_hash{};
      CHECK(LookupTier1OverrideByHash(exp.stage, ShaderFormatKind::kDxbc, hash, &by_hash));
      CHECK(by_hash.name != nullptr && by_hash.name[0] != '\0');
      CHECK(by_hash.bytecode.data != nullptr && by_hash.bytecode.size >= 4u);
      CHECK(std::memcmp(by_hash.bytecode.data, "DXBC", 4u) == 0);
      CHECK(by_hash.const_ranges == exp.const_ranges);
      CHECK(by_hash.samplers.size() == exp.samplers);
      CHECK(by_hash.semantic_ids == exp.semantic_ids);
    }
#endif
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    {
      Tier1OverrideShader by_hash{};
      CHECK(LookupTier1OverrideByHash(exp.stage, ShaderFormatKind::kSpirv, hash, &by_hash));
      CHECK(by_hash.name != nullptr && by_hash.name[0] != '\0');
      static constexpr uint8_t kSpirvMagic[4] = {0x03u, 0x02u, 0x23u, 0x07u};
      CHECK(by_hash.bytecode.data != nullptr && by_hash.bytecode.size >= 20u);
      CHECK((by_hash.bytecode.size % 4u) == 0u);
      CHECK(std::memcmp(by_hash.bytecode.data, kSpirvMagic, 4u) == 0);
      CHECK(by_hash.const_ranges == exp.const_ranges);
      CHECK(by_hash.samplers.size() == exp.samplers);
      CHECK(by_hash.semantic_ids == exp.semantic_ids);
    }
#endif
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    {
      Tier1OverrideShader by_hash{};
      CHECK(LookupTier1OverrideByHash(exp.stage, ShaderFormatKind::kMsl, hash, &by_hash));
      CHECK(by_hash.bytecode.data != nullptr && by_hash.bytecode.size > 0u);
      CHECK(IsValidMslPayload(by_hash.bytecode.data, by_hash.bytecode.size));
    }
#endif
  }

  // LookupTier1OverrideByHash rejects nullptr, wrong stage, unknown hash, and unknown format
  // without mutating *out.
  {
    const Sha256Digest valid_hash = ParseHexDigest32(kExpected[0].hex);
    CHECK(!LookupTier1OverrideByHash(XenosShaderStage::kPixel, ShaderFormatKind::kSpirv,
                                     valid_hash, nullptr));

    auto check_by_hash_rejected = [](XenosShaderStage st, ShaderFormatKind fmt,
                                     const Sha256Digest& h) {
      Tier1OverrideShader sentinel{};
      sentinel.const_vec4_count = 144u;
      sentinel.name = "by_hash_sentinel";
      sentinel.bytecode.size = 777u;
      CHECK(!LookupTier1OverrideByHash(st, fmt, h, &sentinel));
      CHECK(sentinel.const_vec4_count == 144u);
      CHECK(sentinel.bytecode.size == 777u);
      CHECK(std::strcmp(sentinel.name, "by_hash_sentinel") == 0);
    };

    check_by_hash_rejected(XenosShaderStage::kVertex, ShaderFormatKind::kSpirv, valid_hash);
    Sha256Digest unknown_hash{};
    std::memset(unknown_hash.bytes, 0xCD, sizeof(unknown_hash.bytes));
    check_by_hash_rejected(XenosShaderStage::kPixel, ShaderFormatKind::kSpirv, unknown_hash);
    check_by_hash_rejected(XenosShaderStage::kPixel, static_cast<ShaderFormatKind>(99u),
                           valid_hash);
  }
}

RawInstr MakeVfetchMini(uint32_t dst_reg,
                        uint32_t dst_swiz,
                        VertexFormat fmt,
                        int32_t offset_dwords) {
  RawInstr ins;
  ins.d0 = static_cast<uint32_t>(FetchOpcode::kVertexFetch) | ((dst_reg & 0x3Fu) << 12u) |
           (1u << 19u) | (1u << 30u);  // bit 30 = is_mini_fetch
  ins.d1 = (dst_swiz & 0xFFFu) |
           (static_cast<uint32_t>(SignedRepeatingFractionMode::kZeroClampMinusOne) << 14u) |
           (static_cast<uint32_t>(fmt) << 16u);
  ins.d2 = (static_cast<uint32_t>(offset_dwords) & 0x7FFFFFu) << 8u;
  return ins;
}

RawInstr MakeTfetchDim(uint32_t tf_slot,
                       uint32_t src_reg,
                       uint32_t dst_reg,
                       uint32_t dst_swiz,
                       FetchOpDimension dim) {
  RawInstr ins;
  const uint32_t src_swiz = 0u | (1u << 2u) | (2u << 4u);
  ins.d0 = static_cast<uint32_t>(FetchOpcode::kTextureFetch) | ((src_reg & 0x3Fu) << 5u) |
           ((dst_reg & 0x3Fu) << 12u) | (1u << 19u) | ((tf_slot & 0x1Fu) << 20u) |
           ((src_swiz & 0x3Fu) << 26u);
  ins.d1 = (dst_swiz & 0xFFFu) | (3u << 12u) | (3u << 14u) | (3u << 16u) | (7u << 18u) |
           (7u << 21u) | (3u << 24u) | (3u << 26u);
  ins.d2 = (static_cast<uint32_t>(dim) << 14u);
  return ins;
}

void TestCountXenosShaderIoContracts() {
  using doa4::native_render::CountXenosShaderIoContracts;
  using doa4::native_render::XenosShaderIoContracts;

  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  const uint32_t dst_const = MakeFetchDstSwiz(FetchDestinationSwizzle::k0,
                                              FetchDestinationSwizzle::k0,
                                              FetchDestinationSwizzle::k0,
                                              FetchDestinationSwizzle::k1);

  // 1) Invalid inputs fail closed.
  CHECK(!CountXenosShaderIoContracts(nullptr, 0u).ok);
  const uint32_t bad_len[2]{0u, 0u};
  CHECK(!CountXenosShaderIoContracts(bad_len, 2u).ok);
  const std::vector<uint32_t> bad_exec =
      BuildShader({MakeCfExec(9u, 1u, MakeSeq({true}), true)}, {});
  CHECK(!CountXenosShaderIoContracts(bad_exec.data(), static_cast<uint32_t>(bad_exec.size())).ok);

  // 2) Full vfetch reading memory -> 1 buffer.
  {
    const std::vector<uint32_t> ucode = BuildShader(
        {MakeCfExec(1u, 1u, MakeSeq({true}), true)},
        {MakeVfetch(95u, 0u, 1u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, 8u, 0)});
    const XenosShaderIoContracts io =
        CountXenosShaderIoContracts(ucode.data(), static_cast<uint32_t>(ucode.size()));
    CHECK(io.ok);
    CHECK(io.sampler_count == 0u);
    CHECK(io.vfetch_buffer_count == 1u);
  }

  // 3) Full vfetch with constant-only dst swizzle (uses_memory == false) -> 0 buffers.
  {
    const std::vector<uint32_t> ucode = BuildShader(
        {MakeCfExec(1u, 1u, MakeSeq({true}), true)},
        {MakeVfetch(95u, 0u, 1u, dst_const, VertexFormat::k_32_32_32_FLOAT, 8u, 0)});
    const XenosShaderIoContracts io =
        CountXenosShaderIoContracts(ucode.data(), static_cast<uint32_t>(ucode.size()));
    CHECK(io.ok);
    CHECK(io.vfetch_buffer_count == 0u);
  }

  // 4) Full vfetch (uses_memory == false, vf94) followed by mini vfetch (uses_memory == true)
  // inherits prev_full.vf_slot -> 1 buffer (matching RunPreScan).
  {
    const std::vector<uint32_t> ucode = BuildShader(
        {MakeCfExec(1u, 2u, MakeSeq({true, true}), true)},
        {MakeVfetch(94u, 0u, 1u, dst_const, VertexFormat::k_32_32_32_FLOAT, 8u, 0),
         MakeVfetchMini(2u, dst_xyzw, VertexFormat::k_32_32_FLOAT, 3)});
    const XenosShaderIoContracts io =
        CountXenosShaderIoContracts(ucode.data(), static_cast<uint32_t>(ucode.size()));
    CHECK(io.ok);
    CHECK(io.vfetch_buffer_count == 1u);
  }

  // 5) Mini vfetch with uses_memory == false after uses_memory == false full vfetch -> 0 buffers.
  {
    const std::vector<uint32_t> ucode = BuildShader(
        {MakeCfExec(1u, 2u, MakeSeq({true, true}), true)},
        {MakeVfetch(94u, 0u, 1u, dst_const, VertexFormat::k_32_32_32_FLOAT, 8u, 0),
         MakeVfetchMini(2u, dst_const, VertexFormat::k_32_32_FLOAT, 3)});
    const XenosShaderIoContracts io =
        CountXenosShaderIoContracts(ucode.data(), static_cast<uint32_t>(ucode.size()));
    CHECK(io.ok);
    CHECK(io.vfetch_buffer_count == 0u);
  }

  // 6) Sampler dedup matches RegisterSampler (1D+2D same slot -> 1; 3D same slot -> +1; slot 1 -> +1).
  {
    const std::vector<uint32_t> ucode = BuildShader(
        {MakeCfExec(1u, 5u, MakeSeq({true, true, true, true, true}), true)},
        {MakeTfetchDim(0u, 0u, 1u, dst_xyzw, FetchOpDimension::k2D),
         MakeTfetchDim(0u, 0u, 2u, dst_xyzw, FetchOpDimension::k2D),
         MakeTfetchDim(0u, 0u, 3u, dst_xyzw, FetchOpDimension::k1D),
         MakeTfetchDim(0u, 0u, 4u, dst_xyzw, FetchOpDimension::k3DOrStacked),
         MakeTfetchDim(1u, 0u, 5u, dst_xyzw, FetchOpDimension::k2D)});
    const XenosShaderIoContracts io =
        CountXenosShaderIoContracts(ucode.data(), static_cast<uint32_t>(ucode.size()));
    CHECK(io.ok);
    CHECK(io.sampler_count == 3u);
    CHECK(io.vfetch_buffer_count == 0u);
  }
}

}  // namespace

void TestSpirvD4scFormatIsolation() {
  const std::vector<uint32_t> ps_ucode = BuildSyntheticPsUcode();
  const std::vector<uint32_t> ps_ins = {0x50u | (0u << 8u) | (0xFu << 12u)};
  const std::vector<uint8_t> ps_blob =
      BuildSyntheticPsContainer(ps_ucode, 0x00000200u, 0u, 0u, false, ps_ins);
  ParsedGuestShader ps_parsed;
  CHECK(ParseGuestShaderContainer(ps_blob.data(), ps_blob.size(), &ps_parsed));

  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const std::filesystem::path v9_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion));
  const std::filesystem::path v9_spv_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion) + "_spv");
  const std::filesystem::path v9_msl_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion) + "_msl");

  // Compile DXBC into v<ver>/ using the default format parameter and verify v<ver>_msl/ creation.
  NativeShaderCache dxbc_cache;
  dxbc_cache.SetCacheDirectory(tmp_root);
  CHECK(dxbc_cache.GetCacheDirectory() == v9_dir);
  CHECK(dxbc_cache.GetSpvCacheDirectory() == v9_spv_dir);
  CHECK(dxbc_cache.GetMslCacheDirectory() == v9_msl_dir);
  CHECK(std::filesystem::is_directory(v9_msl_dir));
  const CompiledTier2Shader dxbc_res =
      dxbc_cache.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {});
  CHECK(dxbc_res.ok);
  CHECK(dxbc_res.format == ShaderFormatKind::kDxbc);
  CHECK(dxbc_res.dxbc.size() >= 4u && std::memcmp(dxbc_res.dxbc.data(), "DXBC", 4u) == 0);
  dxbc_cache.SetCacheDirectory({});
  CHECK(dxbc_cache.GetMslCacheDirectory().empty());

  std::filesystem::path dxbc_path;
  for (const auto& entry : std::filesystem::directory_iterator(v9_dir, ec)) {
    if (entry.path().extension() == ".dxbc") {
      dxbc_path = entry.path();
      break;
    }
  }
  CHECK(!dxbc_path.empty());
  std::vector<uint8_t> valid_dxbc_raw;
  CHECK(ReadRawFile(dxbc_path, valid_dxbc_raw));

  // Locate bytecode length offset inside the D4SC payload and build a synthetic valid SPIR-V D4SC.
  // Header(16) + flags(8) + counts(12) + samplers(4+3) + vfetch(4+0) + semantics(4+1) + ranges(4+0) = 56.
  const size_t bc_len_off = 56u;
  CHECK(valid_dxbc_raw.size() > bc_len_off + 8u);
  CHECK(std::memcmp(valid_dxbc_raw.data() + bc_len_off + 4u, "DXBC", 4u) == 0);

  auto make_spv_d4sc = [&](const std::vector<uint8_t>& spv_bytes) {
    std::vector<uint8_t> raw(valid_dxbc_raw.begin(), valid_dxbc_raw.begin() + bc_len_off);
    const uint32_t sz = static_cast<uint32_t>(spv_bytes.size());
    raw.push_back(static_cast<uint8_t>(sz & 0xFFu));
    raw.push_back(static_cast<uint8_t>((sz >> 8u) & 0xFFu));
    raw.push_back(static_cast<uint8_t>((sz >> 16u) & 0xFFu));
    raw.push_back(static_cast<uint8_t>((sz >> 24u) & 0xFFu));
    raw.insert(raw.end(), spv_bytes.begin(), spv_bytes.end());
    PatchD4scCrc(raw);
    return raw;
  };

  std::vector<uint8_t> fake_spv = {
      0x03u, 0x02u, 0x23u, 0x07u,  // SPIR-V magic
      0x00u, 0x00u, 0x01u, 0x00u,  // version 1.0
      0x00u, 0x00u, 0x00u, 0x00u,  // generator
      0x01u, 0x00u, 0x00u, 0x00u,  // bound
      0x00u, 0x00u, 0x00u, 0x00u,  // schema
  };
  const std::vector<uint8_t> valid_spv_raw = make_spv_d4sc(fake_spv);
  std::filesystem::create_directories(v9_spv_dir, ec);
  const std::filesystem::path spv_path = v9_spv_dir / (dxbc_path.stem().string() + ".spv");
  CHECK(WriteRawFile(spv_path, valid_spv_raw));

  // Fresh cache requesting kSpirv must hit v9_spv/*.spv with zero compiles.
  NativeShaderCache spv_cache;
  spv_cache.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader spv_loaded =
      spv_cache.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
  CHECK(spv_loaded.ok);
  CHECK(spv_loaded.from_disk_cache);
  CHECK(spv_loaded.format == ShaderFormatKind::kSpirv);
  CHECK(spv_loaded.dxbc == fake_spv);
  CHECK(spv_cache.GetCompileCount() == 0u);

  // Cross-format isolation 1: valid DXBC D4SC placed in v9_spv/*.spv must be rejected.
  CHECK(WriteRawFile(spv_path, valid_dxbc_raw));
  {
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
    CHECK(!res.from_disk_cache);
  }

  // Cross-format isolation 2: SPIR-V payload < 20 bytes must be rejected.
  {
    std::vector<uint8_t> short_spv(fake_spv.begin(), fake_spv.begin() + 16);
    CHECK(WriteRawFile(spv_path, make_spv_d4sc(short_spv)));
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
    CHECK(!res.from_disk_cache);
  }

  // Cross-format isolation 3: SPIR-V payload not multiple of 4 must be rejected.
  {
    std::vector<uint8_t> unaligned_spv = fake_spv;
    unaligned_spv.push_back(0x00u);
    unaligned_spv.push_back(0x00u);
    CHECK(WriteRawFile(spv_path, make_spv_d4sc(unaligned_spv)));
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
    CHECK(!res.from_disk_cache);
  }

  // Cross-format isolation 4: valid SPIR-V D4SC placed in v<ver>/*.dxbc must be rejected for kDxbc.
  CHECK(WriteRawFile(dxbc_path, valid_spv_raw));
  {
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kDxbc);
    CHECK(res.ok);
    CHECK(!res.from_disk_cache);
    CHECK(res.format == ShaderFormatKind::kDxbc);
    CHECK(res.dxbc == dxbc_res.dxbc);
  }

  // Valid synthetic MSL payload (UTF-8, no trailing NUL) in v<ver>_msl/<stem>.msl hits disk.
  const std::string fake_msl_str =
      "#include <metal_stdlib>\nusing namespace metal;\n"
      "fragment float4 main0() { return float4(1.0); }\n";
  const std::vector<uint8_t> fake_msl(fake_msl_str.begin(), fake_msl_str.end());
  CHECK(IsValidMslPayload(fake_msl.data(), fake_msl.size()));
  const std::vector<uint8_t> valid_msl_raw = make_spv_d4sc(fake_msl);
  const std::filesystem::path msl_path = v9_msl_dir / (dxbc_path.stem().string() + ".msl");
  CHECK(WriteRawFile(msl_path, valid_msl_raw));
  {
    NativeShaderCache msl_cache;
    msl_cache.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader msl_loaded =
        msl_cache.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
    CHECK(msl_loaded.ok);
    CHECK(msl_loaded.from_disk_cache);
    CHECK(msl_loaded.format == ShaderFormatKind::kMsl);
    CHECK(msl_loaded.dxbc == fake_msl);
    CHECK(msl_cache.GetCompileCount() == 0u);
  }

  // Cross-format isolation 5: valid DXBC D4SC placed in v<ver>_msl/*.msl must be rejected.
  CHECK(WriteRawFile(msl_path, valid_dxbc_raw));
  {
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
    CHECK(!res.from_disk_cache);
  }

  // Cross-format isolation 6: valid SPIR-V D4SC placed in v<ver>_msl/*.msl must be rejected.
  CHECK(WriteRawFile(msl_path, valid_spv_raw));
  {
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
    CHECK(!res.from_disk_cache);
  }

  // Cross-format isolation 7: MSL payload with trailing '\0' byte placed in v<ver>_msl/*.msl must be rejected.
  {
    std::vector<uint8_t> nul_msl = fake_msl;
    nul_msl.push_back(0x00u);
    CHECK(!IsValidMslPayload(nul_msl.data(), nul_msl.size()));
    CHECK(WriteRawFile(msl_path, make_spv_d4sc(nul_msl)));
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
    CHECK(!res.from_disk_cache);
  }

  // Cross-format isolation 8: MSL payload missing "main0" placed in v<ver>_msl/*.msl must be rejected.
  {
    const std::string bad_entry_str =
        "#include <metal_stdlib>\nusing namespace metal;\n"
        "fragment float4 not_main() { return float4(1.0); }\n";
    const std::vector<uint8_t> bad_entry(bad_entry_str.begin(), bad_entry_str.end());
    CHECK(!IsValidMslPayload(bad_entry.data(), bad_entry.size()));
    CHECK(WriteRawFile(msl_path, make_spv_d4sc(bad_entry)));
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
    CHECK(!res.from_disk_cache);
  }

  // Cross-format isolation 9 (reverse): valid MSL D4SC placed in v<ver>/*.dxbc must be rejected for kDxbc.
  CHECK(WriteRawFile(dxbc_path, valid_msl_raw));
  {
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kDxbc);
    CHECK(res.ok);
    CHECK(!res.from_disk_cache);
    CHECK(res.format == ShaderFormatKind::kDxbc);
    CHECK(res.dxbc == dxbc_res.dxbc);
  }

  // Cross-format isolation 10 (reverse): valid MSL D4SC placed in v<ver>_spv/*.spv must be rejected for kSpirv.
  CHECK(WriteRawFile(spv_path, valid_msl_raw));
  {
    NativeShaderCache fresh;
    fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader res =
        fresh.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
    CHECK(!res.from_disk_cache);
  }

  // Uncached kMsl (GetOrCompile and CompileGlslToMsl) fail cleanly without SPIRV-Cross.
#ifndef DOA4_HAS_SPIRV_CROSS
  {
    NativeShaderCache mem;
    mem.SetCacheDirectory({});
    const CompiledTier2Shader msl_res =
        mem.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
    CHECK(!msl_res.ok);
    CHECK(!msl_res.error.empty());

    std::vector<uint8_t> msl_out;
    std::string msl_err;
    CHECK(!mem.CompileGlslToMsl("#version 450\nvoid main(){}\n", XenosShaderStage::kVertex,
                                msl_out, msl_err));
    CHECK(!msl_err.empty());
    CHECK(msl_out.empty());
  }
#endif

  // CompileGlslToSpirv reports clean error when built without glslang.
#ifndef DOA4_HAS_GLSLANG
  {
    NativeShaderCache mem;
    std::vector<uint8_t> spv_out;
    std::string err;
    CHECK(!mem.CompileGlslToSpirv("#version 450\nvoid main(){}\n", XenosShaderStage::kVertex,
                                  spv_out, err));
    CHECK(!err.empty());
  }
#endif

  std::filesystem::remove_all(tmp_root, ec);
}

void TestShaderCacheStatsAndSdlFormatHelpers() {
  // Verify per-shader vs device-creation SDL format mapping (preserving MSL | METALLIB).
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

  const ParsedGuestShader ps = MakeDistinctSyntheticPs(3u);

  // 1) Cold compile (memory + disk miss) records miss + compile timing.
  NativeShaderCache cache1;
  cache1.SetCacheDirectory(tmp_root);
  const NativeShaderCacheStats init_stats = cache1.GetStats();
  CHECK(init_stats.translate_us == 0u);
  CHECK(init_stats.compile_us == 0u);
  CHECK(init_stats.disk_read_us == 0u);
  CHECK(init_stats.cache_hits == 0u);
  CHECK(init_stats.cache_misses == 0u);

  const CompiledTier2Shader r1 = cache1.GetOrCompile(ps, nullptr, 0u, false, false, {});
  CHECK(r1.ok);
  CHECK(!r1.from_disk_cache);
  const NativeShaderCacheStats cold_stats = cache1.GetStats();
  CHECK(cold_stats.cache_misses == 1u);
  CHECK(cold_stats.cache_hits == 0u);
  CHECK(cold_stats.compile_us > 0u);

  // 2) Repeat lookup hits memory cache.
  const CompiledTier2Shader r2 = cache1.GetOrCompile(ps, nullptr, 0u, false, false, {});
  CHECK(r2.ok);
  const NativeShaderCacheStats mem_hit_stats = cache1.GetStats();
  CHECK(mem_hit_stats.cache_misses == 1u);
  CHECK(mem_hit_stats.cache_hits == 1u);
  CHECK(mem_hit_stats.compile_us == cold_stats.compile_us);
  CHECK(mem_hit_stats.translate_us == cold_stats.translate_us);

  // 3) ResetStats clears all counters.
  cache1.ResetStats();
  const NativeShaderCacheStats cleared = cache1.GetStats();
  CHECK(cleared.translate_us == 0u);
  CHECK(cleared.compile_us == 0u);
  CHECK(cleared.disk_read_us == 0u);
  CHECK(cleared.cache_hits == 0u);
  CHECK(cleared.cache_misses == 0u);

  // 4) Fresh cache hits disk with zero translate/compile time.
  NativeShaderCache cache2;
  cache2.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader r3 = cache2.GetOrCompile(ps, nullptr, 0u, false, false, {});
  CHECK(r3.ok);
  CHECK(r3.from_disk_cache);
  const NativeShaderCacheStats disk_stats = cache2.GetStats();
  CHECK(disk_stats.cache_hits == 1u);
  CHECK(disk_stats.cache_misses == 0u);
  CHECK(disk_stats.compile_us == 0u);
  CHECK(disk_stats.translate_us == 0u);

  // 5) 4 concurrent threads requesting the same uncached shader yield 1 miss + 3 coalesced hits.
  {
    const ParsedGuestShader shared = MakeDistinctSyntheticPs(4u);
    NativeShaderCache conc;
    conc.SetCacheDirectory(tmp_root);
    constexpr size_t kThreads = 4u;
    std::barrier gate(static_cast<std::ptrdiff_t>(kThreads));
    std::vector<CompiledTier2Shader> out(kThreads);
    std::vector<std::thread> threads;
    for (size_t i = 0u; i < kThreads; ++i) {
      threads.emplace_back([&, i]() {
        gate.arrive_and_wait();
        out[i] = conc.GetOrCompile(shared, nullptr, 0u, false, false, {});
      });
    }
    for (std::thread& t : threads) t.join();
    const NativeShaderCacheStats conc_stats = conc.GetStats();
    CHECK(conc_stats.cache_misses == 1u);
    CHECK(conc_stats.cache_hits == kThreads - 1u);
    CHECK(conc_stats.compile_us > 0u);
    for (const CompiledTier2Shader& r : out) {
      CHECK(r.ok);
    }
  }

  // 6) Distinct enable_alpha_test variants cache and compile independently on disk & memory.
  {
    const ParsedGuestShader ps_at = MakeDistinctSyntheticPs(5u);
    NativeShaderCache at_cache;
    at_cache.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader opaque =
        at_cache.GetOrCompile(ps_at, nullptr, 0u, false, false, {}, ShaderFormatKind::kDxbc, false);
    const CompiledTier2Shader tested =
        at_cache.GetOrCompile(ps_at, nullptr, 0u, false, false, {}, ShaderFormatKind::kDxbc, true);
    CHECK(opaque.ok && tested.ok);
    CHECK(!opaque.from_disk_cache && !tested.from_disk_cache);
    CHECK(opaque.dxbc != tested.dxbc);
    const CompiledTier2Shader opaque_hit =
        at_cache.GetOrCompile(ps_at, nullptr, 0u, false, false, {}, ShaderFormatKind::kDxbc, false);
    CHECK(opaque_hit.ok && opaque_hit.dxbc == opaque.dxbc);
  }

  std::filesystem::remove_all(tmp_root, ec);
}

void TestVariantKeyAndLoadCachedByDigest() {
  const std::vector<uint32_t> vs_ucode = BuildSyntheticVsUcode();
  const std::vector<uint32_t> vs_outs = {0x50u | (0u << 8u) | (0xFu << 12u)};
  const std::vector<uint8_t> vs_blob =
      BuildSyntheticVsContainer(vs_ucode, 0x00000003u, 0u, false, 1u, 5u, 0u, vs_outs);
  ParsedGuestShader vs_parsed;
  CHECK(ParseGuestShaderContainer(vs_blob.data(), vs_blob.size(), &vs_parsed));

  const ParsedGuestShader ps_parsed = MakeDistinctSyntheticPs(6u);

  GuestVertexDeclKey decl{};
  decl.element_count = 1u;
  decl.elements[0] = GuestVertexElement{2u, 16u, 0x2C23A6u, 0u, 5u, 0u};
  decl.stream_strides_dwords[2] = 6u;

  const Sha256Digest expected_vs_key =
      ComputeVariantKey(vs_parsed, &decl, 0u, false, false, {}, false);
  const Sha256Digest expected_ps_key =
      ComputeVariantKey(ps_parsed, nullptr, 0u, false, false, {}, true);
  CHECK(expected_vs_key != Sha256Digest{});
  CHECK(expected_ps_key != Sha256Digest{});
  CHECK(expected_vs_key != expected_ps_key);

  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  // 1) Cold compile populates exact variant_key matching ComputeVariantKey.
  NativeShaderCache cache1;
  cache1.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader vs_miss = cache1.GetOrCompile(vs_parsed, &decl, 0u, false, false, {});
  CHECK(vs_miss.ok);
  CHECK(!vs_miss.from_disk_cache);
  CHECK(vs_miss.variant_key == expected_vs_key);

  const CompiledTier2Shader ps_miss = cache1.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {});
  CHECK(ps_miss.ok);
  CHECK(!ps_miss.from_disk_cache);
  CHECK(ps_miss.variant_key == expected_ps_key);

  // 2) Memory hit via GetOrCompile preserves exact variant_key.
  const CompiledTier2Shader vs_mem = cache1.GetOrCompile(vs_parsed, &decl, 0u, false, false, {});
  CHECK(vs_mem.ok);
  CHECK(vs_mem.variant_key == expected_vs_key);

  // 3) LoadCachedByDigest hits memory cache directly and increments cache_hits without misses.
  cache1.ResetStats();
  const uint64_t compiles_before = cache1.GetCompileCount();
  const CompiledTier2Shader vs_by_mem =
      cache1.LoadCachedByDigest(expected_vs_key, XenosShaderStage::kVertex, ShaderFormatKind::kDxbc);
  CHECK(vs_by_mem.ok);
  CHECK(vs_by_mem.variant_key == expected_vs_key);
  CHECK(vs_by_mem.dxbc == vs_miss.dxbc);
  CHECK(cache1.GetCompileCount() == compiles_before);
  {
    const NativeShaderCacheStats s = cache1.GetStats();
    CHECK(s.cache_hits == 1u);
    CHECK(s.cache_misses == 0u);
    CHECK(s.compile_us == 0u);
  }

  // 4) LoadCachedByDigest rejects wrong stage even when digest is already in memory cache.
  {
    const CompiledTier2Shader wrong_stage_mem =
        cache1.LoadCachedByDigest(expected_vs_key, XenosShaderStage::kPixel, ShaderFormatKind::kDxbc);
    CHECK(!wrong_stage_mem.ok);
    const NativeShaderCacheStats s = cache1.GetStats();
    CHECK(s.cache_hits == 1u);
    CHECK(s.cache_misses == 0u);
  }

  // 5) Fresh cache: GetOrCompile disk hit populates variant_key.
  {
    NativeShaderCache cache_get;
    cache_get.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader ps_disk =
        cache_get.GetOrCompile(ps_parsed, nullptr, 0u, false, false, {});
    CHECK(ps_disk.ok);
    CHECK(ps_disk.from_disk_cache);
    CHECK(ps_disk.variant_key == expected_ps_key);
    CHECK(cache_get.GetCompileCount() == 0u);
  }

  // 6) Fresh cache: LoadCachedByDigest hits disk, populates memory cache, increments cache_hits_.
  NativeShaderCache cache2;
  cache2.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader vs_by_disk =
      cache2.LoadCachedByDigest(expected_vs_key, XenosShaderStage::kVertex, ShaderFormatKind::kDxbc);
  CHECK(vs_by_disk.ok);
  CHECK(vs_by_disk.from_disk_cache);
  CHECK(vs_by_disk.variant_key == expected_vs_key);
  CHECK(vs_by_disk.dxbc == vs_miss.dxbc);
  CHECK(vs_by_disk.num_storage_buffers == vs_miss.num_storage_buffers);
  CHECK(vs_by_disk.semantic_ids == vs_miss.semantic_ids);
  CHECK(cache2.GetCompileCount() == 0u);
  {
    const NativeShaderCacheStats s = cache2.GetStats();
    CHECK(s.cache_hits == 1u);
    CHECK(s.cache_misses == 0u);
    CHECK(s.compile_us == 0u);
  }

  // Delete the .dxbc file on disk and verify second LoadCachedByDigest hits memory cache populated
  // by the first call!
  const std::filesystem::path vs_disk_file =
      cache2.GetCacheDirectory() / (expected_vs_key.Hex() + ".dxbc");
  CHECK(std::filesystem::exists(vs_disk_file));
  CHECK(std::filesystem::remove(vs_disk_file, ec));
  const CompiledTier2Shader vs_by_mem2 =
      cache2.LoadCachedByDigest(expected_vs_key, XenosShaderStage::kVertex, ShaderFormatKind::kDxbc);
  CHECK(vs_by_mem2.ok);
  CHECK(vs_by_mem2.variant_key == expected_vs_key);
  CHECK(vs_by_mem2.dxbc == vs_miss.dxbc);
  {
    const NativeShaderCacheStats s = cache2.GetStats();
    CHECK(s.cache_hits == 2u);
    CHECK(s.cache_misses == 0u);
  }

  // 7) Fresh cache: LoadCachedByDigest rejects wrong stage on disk without incrementing misses.
  {
    NativeShaderCache cache3;
    cache3.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader wrong_stage_disk = cache3.LoadCachedByDigest(
        expected_ps_key, XenosShaderStage::kVertex, ShaderFormatKind::kDxbc);
    CHECK(!wrong_stage_disk.ok);
    const NativeShaderCacheStats s = cache3.GetStats();
    CHECK(s.cache_hits == 0u);
    CHECK(s.cache_misses == 0u);
    CHECK(cache3.GetCompileCount() == 0u);
  }

  // 8) Missing digest returns ok == false without incrementing cache_misses_ or writing to disk.
  {
    NativeShaderCache cache4;
    cache4.SetCacheDirectory(tmp_root);
    const Sha256Digest missing_digest = ComputeSha256("definitely_not_cached_digest", 28u);
    const std::filesystem::path missing_file =
        cache4.GetCacheDirectory() / (missing_digest.Hex() + ".dxbc");
    CHECK(!std::filesystem::exists(missing_file));
    const CompiledTier2Shader miss =
        cache4.LoadCachedByDigest(missing_digest, XenosShaderStage::kPixel, ShaderFormatKind::kDxbc);
    CHECK(!miss.ok);
    CHECK(!std::filesystem::exists(missing_file));
    const NativeShaderCacheStats s = cache4.GetStats();
    CHECK(s.cache_hits == 0u);
    CHECK(s.cache_misses == 0u);
    CHECK(cache4.GetCompileCount() == 0u);

    // Unsupported format also returns ok == false with zero misses.
    const CompiledTier2Shader bad_fmt = cache4.LoadCachedByDigest(
        expected_ps_key, XenosShaderStage::kPixel, static_cast<ShaderFormatKind>(99u));
    CHECK(!bad_fmt.ok);
    CHECK(cache4.GetStats().cache_misses == 0u);
  }

  // 9) Concurrent LoadCachedByDigest (missing on disk) + GetOrCompile for the same digest:
  // Run across 8 distinct cold shaders so both thread interleavings are reliably exercised;
  // GetOrCompile must always compile cleanly instead of inheriting load_only miss failure.
  {
    NativeShaderCache race_cache;
    race_cache.SetCacheDirectory(tmp_root);
    for (uint32_t iter = 0u; iter < 8u; ++iter) {
      const ParsedGuestShader race_ps = MakeDistinctSyntheticPs(7u + iter);
      const Sha256Digest race_key = ComputeVariantKey(race_ps, nullptr, 0u, false, false, {}, true);
      std::barrier gate(2);
      CompiledTier2Shader load_res;
      CompiledTier2Shader comp_res;
      std::thread t_load([&]() {
        gate.arrive_and_wait();
        load_res = race_cache.LoadCachedByDigest(race_key, XenosShaderStage::kPixel,
                                                 ShaderFormatKind::kDxbc);
      });
      std::thread t_comp([&]() {
        gate.arrive_and_wait();
        comp_res = race_cache.GetOrCompile(race_ps, nullptr, 0u, false, false, {});
      });
      t_load.join();
      t_comp.join();
      CHECK(comp_res.ok);
      CHECK(comp_res.variant_key == race_key);
      if (load_res.ok) {
        CHECK(load_res.variant_key == race_key);
        CHECK(load_res.dxbc == comp_res.dxbc);
      }
    }
  }

  // 10) LoadCachedByDigest with SPIR-V format loads from v<ver>_spv/*.spv with variant_key set.
  {
    const std::filesystem::path dxbc_file =
        cache1.GetCacheDirectory() / (expected_ps_key.Hex() + ".dxbc");
    std::vector<uint8_t> valid_dxbc_raw;
    CHECK(ReadRawFile(dxbc_file, valid_dxbc_raw));
    const size_t bc_len_off = 56u;
    CHECK(valid_dxbc_raw.size() > bc_len_off + 8u);
    std::vector<uint8_t> fake_spv = {
        0x03u, 0x02u, 0x23u, 0x07u, 0x00u, 0x00u, 0x01u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x01u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
    };
    std::vector<uint8_t> spv_d4sc(valid_dxbc_raw.begin(), valid_dxbc_raw.begin() + bc_len_off);
    const uint32_t sz = static_cast<uint32_t>(fake_spv.size());
    spv_d4sc.push_back(static_cast<uint8_t>(sz & 0xFFu));
    spv_d4sc.push_back(static_cast<uint8_t>((sz >> 8u) & 0xFFu));
    spv_d4sc.push_back(static_cast<uint8_t>((sz >> 16u) & 0xFFu));
    spv_d4sc.push_back(static_cast<uint8_t>((sz >> 24u) & 0xFFu));
    spv_d4sc.insert(spv_d4sc.end(), fake_spv.begin(), fake_spv.end());
    PatchD4scCrc(spv_d4sc);
    const std::filesystem::path spv_file =
        cache1.GetSpvCacheDirectory() / (expected_ps_key.Hex() + ".spv");
    CHECK(WriteRawFile(spv_file, spv_d4sc));

    NativeShaderCache spv_cache;
    spv_cache.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader spv_res = spv_cache.LoadCachedByDigest(
        expected_ps_key, XenosShaderStage::kPixel, ShaderFormatKind::kSpirv);
    CHECK(spv_res.ok);
    CHECK(spv_res.from_disk_cache);
    CHECK(spv_res.format == ShaderFormatKind::kSpirv);
    CHECK(spv_res.variant_key == expected_ps_key);
    CHECK(spv_res.dxbc == fake_spv);
    CHECK(spv_cache.GetStats().cache_hits == 1u);
    CHECK(spv_cache.GetStats().cache_misses == 0u);
    CHECK(spv_cache.GetCompileCount() == 0u);
  }

  std::filesystem::remove_all(tmp_root, ec);
}

int main() {
  TestSha256Vectors();
  TestParseGuestShaderContainerVsAndPs();
  TestParseGuestShaderRuntimeObjectVsAndPs();
  TestDiskCacheRoundtripAndCorruption();
  TestIrreducibleOptLevel0Fallback();
  TestLargeHlslFastCompileThreshold();
  TestMidSizeAndTinyHlslCompileThreshold();
  TestConcurrentGetOrCompileDeduplicatesSameKey();
  TestConcurrentGetOrCompileDistinctShadersParallel();
  TestShaderVariantManifestRoundtripAndGuards();
  TestD4scV9ConstRangesRoundTripAndStaleRejection();
  TestTier1OverrideShaderRegistry();
  TestCountXenosShaderIoContracts();
  TestSpirvD4scFormatIsolation();
  TestShaderCacheStatsAndSdlFormatHelpers();
  TestVariantKeyAndLoadCachedByDigest();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
