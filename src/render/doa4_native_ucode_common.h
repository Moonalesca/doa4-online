// Shared Xenos microcode parsing, pre-scan, constant compaction, IO-contract scanning,
// vertex-fetch resolution, and control-flow helpers shared 1:1 by the HLSL SM5_1 and
// GLSL 450 Vulkan translators so both backends never diverge.
// No C++14 digit separators are used in this file (tools/rollback_patch.py compatibility).
#pragma once

#include "render/doa4_native_ucode_hlsl.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include <rex/xenos/fetch.h>
#include <rex/xenos/format.h>
#include <rex/xenos/state.h>
#include <rex/xenos/ucode.h>

namespace doa4::native_render::ucode_detail {

using rex::xenos::FetchOpDimension;
using rex::xenos::SignedRepeatingFractionMode;
using rex::xenos::VertexFormat;
using rex::xenos::ucode::AluInstruction;
using rex::xenos::ucode::AluScalarOpcode;
using rex::xenos::ucode::AluVectorOpcode;
using rex::xenos::ucode::ControlFlowInstruction;
using rex::xenos::ucode::ControlFlowOpcode;
using rex::xenos::ucode::ExportRegister;
using rex::xenos::ucode::FetchDestinationSwizzle;
using rex::xenos::ucode::FetchInstruction;
using rex::xenos::ucode::FetchOpcode;
using rex::xenos::ucode::GetFetchDestinationComponentSwizzle;
using rex::xenos::ucode::IsControlFlowOpcodeEnd;
using rex::xenos::ucode::IsControlFlowOpcodeExec;
using rex::xenos::ucode::TextureFetchInstruction;
using rex::xenos::ucode::UnpackControlFlowInstructions;
using rex::xenos::ucode::VertexFetchInstruction;

inline constexpr uint32_t kMaxSamplers = 16u;
inline constexpr uint32_t kMaxVfetchBuffers = 8u;
inline constexpr uint32_t kMaxTempRegs = 64u;
inline constexpr uint32_t kCfGuardLimit = 16384u;

inline constexpr char kCompChars[4] = {'x', 'y', 'z', 'w'};

inline uint32_t GetVecOpCount(AluVectorOpcode op) {
  switch (op) {
    case AluVectorOpcode::kFrc:
    case AluVectorOpcode::kTrunc:
    case AluVectorOpcode::kFloor:
    case AluVectorOpcode::kMax4:
      return 1u;
    case AluVectorOpcode::kMad:
    case AluVectorOpcode::kCndEq:
    case AluVectorOpcode::kCndGe:
    case AluVectorOpcode::kCndGt:
    case AluVectorOpcode::kDp2Add:
      return 3u;
    default:
      return 2u;
  }
}

inline bool VecOpChangesState(AluVectorOpcode op) {
  switch (op) {
    case AluVectorOpcode::kSetpEqPush:
    case AluVectorOpcode::kSetpNePush:
    case AluVectorOpcode::kSetpGtPush:
    case AluVectorOpcode::kSetpGePush:
    case AluVectorOpcode::kKillEq:
    case AluVectorOpcode::kKillGt:
    case AluVectorOpcode::kKillGe:
    case AluVectorOpcode::kKillNe:
    case AluVectorOpcode::kMaxA:
      return true;
    default:
      return false;
  }
}

inline bool VecOpKillsPixel(AluVectorOpcode op) {
  return op == AluVectorOpcode::kKillEq || op == AluVectorOpcode::kKillGt ||
         op == AluVectorOpcode::kKillGe || op == AluVectorOpcode::kKillNe;
}

inline bool ScaOpIsConstReg(AluScalarOpcode op) {
  return op == AluScalarOpcode::kMulsc0 || op == AluScalarOpcode::kMulsc1 ||
         op == AluScalarOpcode::kAddsc0 || op == AluScalarOpcode::kAddsc1 ||
         op == AluScalarOpcode::kSubsc0 || op == AluScalarOpcode::kSubsc1;
}

inline bool ScaOpKillsPixel(AluScalarOpcode op) {
  return op == AluScalarOpcode::kKillsEq || op == AluScalarOpcode::kKillsGt ||
         op == AluScalarOpcode::kKillsGe || op == AluScalarOpcode::kKillsNe ||
         op == AluScalarOpcode::kKillsOne;
}

inline bool ScaOpUsesTwoComps(AluScalarOpcode op) {
  switch (op) {
    case AluScalarOpcode::kAdds:
    case AluScalarOpcode::kMuls:
    case AluScalarOpcode::kMulsPrev2:
    case AluScalarOpcode::kMaxs:
    case AluScalarOpcode::kMins:
    case AluScalarOpcode::kMaxAs:
    case AluScalarOpcode::kMaxAsf:
    case AluScalarOpcode::kSubs:
      return true;
    default:
      return false;
  }
}

inline bool ScaOpUpdatesPs(AluScalarOpcode op) {
  return op != AluScalarOpcode::kRetainPrev;
}

inline bool IsFlowControlCfOpcode(ControlFlowOpcode op) {
  return op == ControlFlowOpcode::kLoopStart || op == ControlFlowOpcode::kLoopEnd ||
         op == ControlFlowOpcode::kCondCall || op == ControlFlowOpcode::kReturn ||
         op == ControlFlowOpcode::kCondJmp;
}

inline bool IsCondExecEndOpcode(ControlFlowOpcode op) {
  return op == ControlFlowOpcode::kCondExecEnd || op == ControlFlowOpcode::kCondExecPredEnd ||
         op == ControlFlowOpcode::kCondExecPredCleanEnd;
}

inline bool IsIgnorableCfOpcode(ControlFlowOpcode op) {
  return op == ControlFlowOpcode::kNop || op == ControlFlowOpcode::kAlloc ||
         op == ControlFlowOpcode::kMarkVSFetchDone;
}

inline std::string FormatFloat(float v) {
  if (!std::isfinite(v)) {
    return "0.0";
  }
  char buf[64];
  std::snprintf(buf, sizeof(buf), "%.9g", static_cast<double>(v));
  std::string s(buf);
  if (s.find('.') == std::string::npos && s.find('e') == std::string::npos &&
      s.find('E') == std::string::npos) {
    s += ".0";
  }
  return s;
}

inline std::string FormatMask(uint32_t mask) {
  std::string s;
  for (uint32_t c = 0; c < 4u; ++c) {
    if ((mask & (1u << c)) != 0u) {
      s.push_back(kCompChars[c]);
    }
  }
  return s;
}

inline uint32_t FormatWordCount(VertexFormat fmt) {
  switch (fmt) {
    case VertexFormat::k_8_8_8_8:
    case VertexFormat::k_2_10_10_10:
    case VertexFormat::k_10_11_11:
    case VertexFormat::k_11_11_10:
    case VertexFormat::k_16_16:
    case VertexFormat::k_16_16_FLOAT:
    case VertexFormat::k_32:
    case VertexFormat::k_32_FLOAT:
      return 1u;
    case VertexFormat::k_16_16_16_16:
    case VertexFormat::k_16_16_16_16_FLOAT:
    case VertexFormat::k_32_32:
    case VertexFormat::k_32_32_FLOAT:
      return 2u;
    case VertexFormat::k_32_32_32_FLOAT:
      return 3u;
    case VertexFormat::k_32_32_32_32:
    case VertexFormat::k_32_32_32_32_FLOAT:
      return 4u;
    default:
      return 0u;
  }
}

inline uint8_t NormalizeSamplerDim(FetchOpDimension dim) {
  switch (dim) {
    case FetchOpDimension::k1D:
      return 0u;
    case FetchOpDimension::k2D:
      return 1u;
    case FetchOpDimension::k3DOrStacked:
      return 2u;
    case FetchOpDimension::kCube:
      return 3u;
    default:
      return 1u;
  }
}

struct ResolvedVfetch {
  bool is_mini = false;
  bool predicated = false;
  bool pred_cond = true;
  uint32_t vf_slot = 0;
  uint32_t src_reg = 0;
  bool src_rel = false;
  uint32_t src_swiz = 0;
  uint32_t dst_reg = 0;
  bool dst_rel = false;
  uint32_t dst_swiz = 0;
  VertexFormat format = VertexFormat::kUndefined;
  bool is_signed = false;
  bool is_integer = false;
  SignedRepeatingFractionMode rf_mode = SignedRepeatingFractionMode::kZeroClampMinusOne;
  bool is_index_rounded = false;
  uint32_t stride_dwords = 0;
  int32_t offset_dwords = 0;
  int32_t exp_adjust = 0;
  bool uses_memory = false;
  bool recompute_local_addr = false;
};

struct RawVfetchState {
  bool valid = false;
  uint32_t instr_idx = 0;
  bool has_memory = false;
  uint32_t vf_slot = 0;
  uint32_t src_reg = 0;
  bool src_rel = false;
  uint32_t src_swiz = 0;
  bool is_index_rounded = false;
  uint32_t stride_dwords = 0;
};

inline bool SameRawVfetchState(const RawVfetchState& a, const RawVfetchState& b) {
  return a.valid == b.valid && a.instr_idx == b.instr_idx && a.has_memory == b.has_memory &&
         a.vf_slot == b.vf_slot && a.src_reg == b.src_reg && a.src_rel == b.src_rel &&
         a.src_swiz == b.src_swiz && a.is_index_rounded == b.is_index_rounded &&
         a.stride_dwords == b.stride_dwords;
}

inline uint32_t CombineSwizzle(uint32_t orig_swiz, const uint32_t elem_swiz[4]) {
  uint32_t out = 0u;
  for (uint32_t c = 0; c < 4u; ++c) {
    const uint32_t os = static_cast<uint32_t>(GetFetchDestinationComponentSwizzle(orig_swiz, c));
    const uint32_t mapped = (os <= 3u) ? elem_swiz[os] : os;
    out |= (mapped & 0x7u) << (c * 3u);
  }
  return out;
}

inline bool SwizzleReadsAnyComponent(uint32_t swiz) {
  for (uint32_t c = 0; c < 4u; ++c) {
    if (static_cast<uint32_t>(GetFetchDestinationComponentSwizzle(swiz, c)) <= 3u) {
      return true;
    }
  }
  return false;
}

inline ResolvedVfetch ResolveVertexFetch(
    const VertexFetchInstruction& raw_op,
    uint32_t instr_idx,
    uint32_t body_instr_index,
    const std::unordered_map<uint32_t, const XenosVfetchPatchSlot*>& patch_map,
    const GuestVertexDeclKey* vertex_decl,
    uint8_t override_stream0_stride_dwords,
    RawVfetchState& prev_full) {
  ResolvedVfetch r;
  r.is_mini = raw_op.IsMiniFetch();
  r.predicated = raw_op.IsPredicated();
  r.pred_cond = raw_op.GetPredicateCondition();
  r.dst_reg = raw_op.GetDest();
  r.dst_rel = raw_op.IsDestRelative();
  r.dst_swiz = raw_op.GetDestSwizzle();
  r.format = raw_op.GetDataFormat();
  r.is_signed = raw_op.IsSigned();
  r.is_integer = !raw_op.IsNormalized();
  r.rf_mode = raw_op.GetSignedRFMode();
  r.exp_adjust = raw_op.GetExpAdjust();
  r.offset_dwords = raw_op.GetOffset();

  VertexFetchInstruction base_op = raw_op;
  const auto pit = patch_map.find(body_instr_index);
  if (pit != patch_map.end() && vertex_decl != nullptr) {
    const XenosVfetchPatchSlot& patch = *pit->second;
    const bool has_orig = (patch.orig_dwords[0] | patch.orig_dwords[1] | patch.orig_dwords[2]) != 0u;
    if (has_orig) {
      std::memcpy(&base_op, patch.orig_dwords, sizeof(base_op));
    }
    r.is_mini = base_op.IsMiniFetch();
    r.dst_reg = base_op.GetDest();
    r.dst_rel = base_op.IsDestRelative();
    r.dst_swiz = base_op.GetDestSwizzle();
    r.rf_mode = base_op.GetSignedRFMode();
    r.exp_adjust = base_op.GetExpAdjust();
    if (base_op.IsMiniFetch() && prev_full.valid) {
      r.is_index_rounded = prev_full.is_index_rounded;
      r.src_reg = prev_full.src_reg;
      r.src_rel = prev_full.src_rel;
      r.src_swiz = prev_full.src_swiz;
    } else {
      r.is_index_rounded = base_op.IsIndexRounded();
      r.src_reg = base_op.GetSrcReg();
      r.src_rel = base_op.IsSrcRelative();
      r.src_swiz = base_op.GetSrcSwizzle();
    }

    const uint32_t elem_count = std::min<uint32_t>(vertex_decl->element_count, 32u);
    const GuestVertexElement* matched = nullptr;
    for (uint32_t i = 0; i < elem_count; ++i) {
      const GuestVertexElement& e = vertex_decl->elements[i];
      if (e.usage == patch.usage && e.usage_index == patch.usage_index) {
        matched = &e;
        break;
      }
    }

    if (matched != nullptr) {
      const uint32_t stream = std::min<uint32_t>(matched->stream, 15u);
      const uint32_t t = matched->type;
      r.vf_slot = 95u - stream;
      r.format = static_cast<VertexFormat>(t & 0x3Fu);
      r.is_signed = ((t >> 8u) & 1u) != 0u;
      r.is_integer = ((t >> 9u) & 1u) != 0u;
      uint32_t elem_swiz[4] = {
          (t >> 10u) & 0x7u,
          (t >> 13u) & 0x7u,
          (t >> 16u) & 0x7u,
          (t >> 19u) & 0x7u,
      };
      // Match 8275CBC0.c:83-97: k8in16 decl type swaps X<->Y and Z<->W on real components.
      if ((t & 0xC0u) == 0x40u) {
        for (uint32_t c = 0; c < 4u; ++c) {
          if (elem_swiz[c] <= 3u) {
            elem_swiz[c] ^= 1u;
          }
        }
      }
      r.dst_swiz = CombineSwizzle(base_op.GetDestSwizzle(), elem_swiz);
      r.offset_dwords = static_cast<int32_t>(matched->offset >> 2u);
      r.stride_dwords = (stream == 0u && override_stream0_stride_dwords != 0u)
                            ? static_cast<uint32_t>(override_stream0_stride_dwords)
                            : static_cast<uint32_t>(vertex_decl->stream_strides_dwords[stream]);
    } else {
      // Unmatched element per 8275CBC0.c:63-68 -> vf95 constant (0,0,0,1).
      r.vf_slot = 95u;
      r.format = VertexFormat::k_8_8_8_8;
      r.is_signed = false;
      r.is_integer = false;
      const uint32_t fallback_swiz[4] = {4u, 4u, 4u, 5u};
      r.dst_swiz = CombineSwizzle(base_op.GetDestSwizzle(), fallback_swiz);
      r.offset_dwords = 0;
      r.stride_dwords = (override_stream0_stride_dwords != 0u)
                            ? static_cast<uint32_t>(override_stream0_stride_dwords)
                            : static_cast<uint32_t>(vertex_decl->stream_strides_dwords[0]);
    }

    r.uses_memory = SwizzleReadsAnyComponent(r.dst_swiz) && FormatWordCount(r.format) > 0u;
    if (!r.is_mini) {
      prev_full = RawVfetchState{true, instr_idx, r.uses_memory, r.vf_slot, r.src_reg, r.src_rel,
                                 r.src_swiz, r.is_index_rounded, r.stride_dwords};
    } else if (!prev_full.valid || r.vf_slot != prev_full.vf_slot ||
               r.stride_dwords != prev_full.stride_dwords) {
      // Patched vfetch_mini switched stream/stride: compute local base without clobbering prev_full.
      r.recompute_local_addr = true;
    }
    return r;
  } else if (r.is_mini) {
    if (prev_full.valid) {
      r.vf_slot = prev_full.vf_slot;
      r.src_reg = prev_full.src_reg;
      r.src_rel = prev_full.src_rel;
      r.src_swiz = prev_full.src_swiz;
      r.is_index_rounded = prev_full.is_index_rounded;
      r.stride_dwords = prev_full.stride_dwords;
    }
  } else {
    r.vf_slot = base_op.GetFetchConstantIndex();
    r.src_reg = base_op.GetSrcReg();
    r.src_rel = base_op.IsSrcRelative();
    r.src_swiz = base_op.GetSrcSwizzle();
    r.is_index_rounded = base_op.IsIndexRounded();
    r.stride_dwords = base_op.GetStride();
    if (r.vf_slot == 95u && override_stream0_stride_dwords != 0u) {
      r.stride_dwords = override_stream0_stride_dwords;
    }
    r.uses_memory = SwizzleReadsAnyComponent(r.dst_swiz) && FormatWordCount(r.format) > 0u;
    prev_full = RawVfetchState{true, instr_idx, r.uses_memory, r.vf_slot, r.src_reg, r.src_rel,
                               r.src_swiz, r.is_index_rounded, r.stride_dwords};
    return r;
  }

  r.uses_memory = SwizzleReadsAnyComponent(r.dst_swiz) && FormatWordCount(r.format) > 0u;
  return r;
}

struct InterpInfo {
  uint8_t reg_index = 0;
  uint8_t semantic_id = 0;
  uint8_t comp_mask = 0xFu;
};

struct PreScanState {
  uint32_t cf_pair_bound = 0;
  uint32_t cf_count = 0;
  uint32_t num_regs = 1;
  bool has_flow_control = false;
  bool use_structured_loops = false;
  bool has_cond_exec_end = false;
  bool uses_a0 = false;
  bool uses_aL = false;
  bool uses_rel_temp = false;
  bool uses_p0 = false;
  bool uses_ps = false;
  bool uses_discard = false;
  bool writes_depth = false;
  bool writes_pos = false;
  bool uses_param_gen = false;
  uint8_t param_gen_pos = 0;
  bool uses_bswap = false;
  bool uses_xe_mul = false;
  bool uses_rcpc = false;
  bool uses_rcpf = false;
  bool uses_rsqc = false;
  bool uses_rsqf = false;
  bool uses_logc = false;
  bool uses_muls_prev2 = false;
  bool uses_cube_dir = false;
  bool uses_tex_swiz = false;
  bool uses_tex_lod_grad = false;
  bool uses_vfetch = false;
  bool uses_vf_fmt[64]{};
  bool remap_consts = false;
  std::array<uint16_t, 256u> guest_to_packed{};
  uint32_t written_color_mask = 0;
  std::set<uint8_t> exported_vs_regs;

  std::vector<XenosUsedSamplerBinding> samplers;
  std::unordered_map<uint8_t, uint32_t> sampler_key_to_host;
  std::vector<XenosUsedVfetchBinding> vfetch_buffers;
  std::unordered_map<uint8_t, uint32_t> vf_slot_to_host;
  std::set<uint32_t> force_addr_instrs;

  std::vector<InterpInfo> vs_outputs;
  std::vector<uint8_t> vs_extra_zeros;
  std::vector<InterpInfo> ps_inputs;
  std::vector<uint8_t> semantic_ids;
};

inline int RegisterSampler(PreScanState& st,
                           uint8_t guest_slot,
                           FetchOpDimension dim,
                           std::string& err) {
  const uint8_t ndim = NormalizeSamplerDim(dim);
  const uint8_t key = static_cast<uint8_t>((guest_slot << 2u) | ((ndim == 0u ? 1u : ndim) & 3u));
  const auto it = st.sampler_key_to_host.find(key);
  if (it != st.sampler_key_to_host.end()) {
    if (ndim == 1u) {
      st.samplers[it->second].dimension = 1u;
    }
    return static_cast<int>(it->second);
  }
  if (st.samplers.size() >= kMaxSamplers) {
    err = "Exceeded maximum of 16 unique texture samplers";
    return -1;
  }
  const uint32_t host = static_cast<uint32_t>(st.samplers.size());
  st.samplers.push_back(XenosUsedSamplerBinding{guest_slot, static_cast<uint8_t>(host), ndim});
  st.sampler_key_to_host[key] = host;
  return static_cast<int>(host);
}

inline void BumpReg(PreScanState& st, uint32_t idx) {
  if (idx < kMaxTempRegs && idx + 1u > st.num_regs) {
    st.num_regs = idx + 1u;
  }
}

inline void TrackAluHelpers(const AluInstruction& op, PreScanState& st) {
  const AluVectorOpcode vop = op.GetVectorOpcode();
  const AluScalarOpcode sop = op.GetScalarOpcode();
  switch (vop) {
    case AluVectorOpcode::kMul:
    case AluVectorOpcode::kMad:
    case AluVectorOpcode::kDp4:
    case AluVectorOpcode::kDp3:
    case AluVectorOpcode::kDp2Add:
    case AluVectorOpcode::kDst:
      st.uses_xe_mul = true;
      break;
    case AluVectorOpcode::kMaxA:
      st.uses_a0 = true;
      break;
    case AluVectorOpcode::kSetpEqPush:
    case AluVectorOpcode::kSetpNePush:
    case AluVectorOpcode::kSetpGtPush:
    case AluVectorOpcode::kSetpGePush:
      st.uses_p0 = true;
      break;
    case AluVectorOpcode::kKillEq:
    case AluVectorOpcode::kKillGt:
    case AluVectorOpcode::kKillGe:
    case AluVectorOpcode::kKillNe:
      st.uses_discard = true;
      break;
    default:
      break;
  }
  switch (sop) {
    case AluScalarOpcode::kMuls:
    case AluScalarOpcode::kMulsPrev:
    case AluScalarOpcode::kMulsc0:
    case AluScalarOpcode::kMulsc1:
      st.uses_xe_mul = true;
      break;
    case AluScalarOpcode::kMulsPrev2:
      st.uses_xe_mul = true;
      st.uses_muls_prev2 = true;
      break;
    case AluScalarOpcode::kRcpc:
      st.uses_rcpc = true;
      break;
    case AluScalarOpcode::kRcpf:
      st.uses_rcpf = true;
      break;
    case AluScalarOpcode::kRsqc:
      st.uses_rsqc = true;
      break;
    case AluScalarOpcode::kRsqf:
      st.uses_rsqf = true;
      break;
    case AluScalarOpcode::kLogc:
      st.uses_logc = true;
      break;
    case AluScalarOpcode::kMaxAs:
    case AluScalarOpcode::kMaxAsf:
      st.uses_a0 = true;
      break;
    case AluScalarOpcode::kSetpEq:
    case AluScalarOpcode::kSetpNe:
    case AluScalarOpcode::kSetpGt:
    case AluScalarOpcode::kSetpGe:
    case AluScalarOpcode::kSetpInv:
    case AluScalarOpcode::kSetpPop:
    case AluScalarOpcode::kSetpClr:
    case AluScalarOpcode::kSetpRstr:
      st.uses_p0 = true;
      break;
    case AluScalarOpcode::kKillsEq:
    case AluScalarOpcode::kKillsGt:
    case AluScalarOpcode::kKillsGe:
    case AluScalarOpcode::kKillsNe:
    case AluScalarOpcode::kKillsOne:
      st.uses_discard = true;
      break;
    default:
      break;
  }
  if (op.IsPredicated()) {
    st.uses_p0 = true;
  }
  if (op.GetScalarWriteMask() != 0u || sop != AluScalarOpcode::kRetainPrev) {
    st.uses_ps = true;
  }
  if (op.IsConst0Addressed() || op.IsConst1Addressed()) {
    if (op.IsConstAddressRegisterRelative()) {
      st.uses_a0 = true;
    } else {
      st.uses_aL = true;
    }
  }
  if (op.IsVectorDestRelative() || op.IsScalarDestRelative()) {
    st.uses_aL = true;
    if (!op.IsExport()) {
      st.uses_rel_temp = true;
    }
  }
  const uint32_t vcnt = GetVecOpCount(vop);
  for (uint32_t i = 1; i <= vcnt; ++i) {
    if (op.IsSrcTemp(i)) {
      const uint32_t reg = op.GetSrcReg(i);
      BumpReg(st, AluInstruction::GetSrcTempReg(reg));
      if (AluInstruction::IsSrcTempRelative(reg)) {
        st.uses_aL = true;
        st.uses_rel_temp = true;
      }
    }
  }
  if (ScaOpIsConstReg(sop)) {
    BumpReg(st, op.GetScalarConstRegOpSrcTempReg());
  } else if (sop != AluScalarOpcode::kRetainPrev && sop != AluScalarOpcode::kSetpClr) {
    if (op.IsSrcTemp(3)) {
      const uint32_t reg = op.GetSrcReg(3);
      BumpReg(st, AluInstruction::GetSrcTempReg(reg));
      if (AluInstruction::IsSrcTempRelative(reg)) {
        st.uses_aL = true;
        st.uses_rel_temp = true;
      }
    }
  }
}

inline bool ExtractExecFields(const ControlFlowInstruction& cf,
                              uint32_t& out_addr,
                              uint32_t& out_count,
                              uint32_t& out_seq,
                              bool& out_is_end) {
  const ControlFlowOpcode op = cf.GetOpcode();
  if (!IsControlFlowOpcodeExec(op)) {
    return false;
  }
  out_is_end = IsControlFlowOpcodeEnd(op);
  if (op == ControlFlowOpcode::kExec || op == ControlFlowOpcode::kExecEnd) {
    out_addr = cf.exec.GetAddress();
    out_count = cf.exec.GetCount();
    out_seq = cf.exec.GetSequence();
  } else if (op == ControlFlowOpcode::kCondExecPred || op == ControlFlowOpcode::kCondExecPredEnd) {
    out_addr = cf.cond_exec_pred.GetAddress();
    out_count = cf.cond_exec_pred.GetCount();
    out_seq = cf.cond_exec_pred.GetSequence();
  } else {
    out_addr = cf.cond_exec.GetAddress();
    out_count = cf.cond_exec.GetCount();
    out_seq = cf.cond_exec.GetSequence();
  }
  return true;
}

inline bool RunPreScan(const XenosShaderTranslateInput& input,
                       const std::unordered_map<uint32_t, const XenosVfetchPatchSlot*>& patch_map,
                       PreScanState& st,
                       std::string& error) {
  const uint32_t total_triples = input.ucode_dword_count / 3u;
  st.cf_pair_bound = total_triples;
  for (uint32_t i = 0; i < st.cf_pair_bound; ++i) {
    ControlFlowInstruction ab[2]{};
    UnpackControlFlowInstructions(input.host_ucode_dwords + static_cast<size_t>(i) * 3u, ab);
    for (uint32_t j = 0; j < 2u; ++j) {
      uint32_t exec_addr = 0u;
      uint32_t exec_count = 0u;
      uint32_t seq = 0u;
      bool is_end = false;
      if (ExtractExecFields(ab[j], exec_addr, exec_count, seq, is_end) && exec_count > 0u) {
        st.cf_pair_bound = std::min(st.cf_pair_bound, exec_addr);
      }
    }
  }
  if (st.cf_pair_bound == 0u) {
    error = "Shader contains no control-flow pairs";
    return false;
  }
  st.cf_count = st.cf_pair_bound * 2u;

  const bool is_vs = (input.stage == XenosShaderStage::kVertex);
  const uint32_t sq_regs =
      is_vs ? (input.sq_program_cntl & 0x3Fu) : ((input.sq_program_cntl >> 8u) & 0x3Fu);
  st.num_regs = std::clamp<uint32_t>(sq_regs + 1u, 1u, kMaxTempRegs);

  RawVfetchState prev_full;
  std::set<uint8_t> used_vf_slots;
  bool has_any_loop = false;
  bool has_general_flow = false;
  struct LoopFrame {
    uint32_t start_cf = 0;
    uint32_t loop_id = 0;
    uint32_t skip_addr = 0;
  };
  std::vector<LoopFrame> loop_stack;
  bool loops_are_structured = true;

  for (uint32_t i = 0; i < st.cf_pair_bound; ++i) {
    ControlFlowInstruction ab[2]{};
    UnpackControlFlowInstructions(input.host_ucode_dwords + static_cast<size_t>(i) * 3u, ab);
    for (uint32_t j = 0; j < 2u; ++j) {
      const uint32_t cf_idx = i * 2u + j;
      const ControlFlowInstruction& cf = ab[j];
      const ControlFlowOpcode cf_op = cf.GetOpcode();
      if (IsFlowControlCfOpcode(cf_op)) {
        st.has_flow_control = true;
      }
      if (cf_op == ControlFlowOpcode::kCondCall || cf_op == ControlFlowOpcode::kReturn ||
          cf_op == ControlFlowOpcode::kCondJmp) {
        has_general_flow = true;
      }
      if (cf_op == ControlFlowOpcode::kLoopStart) {
        has_any_loop = true;
        st.uses_aL = true;
        if (loop_stack.size() >= 4u) {
          loops_are_structured = false;
        } else {
          loop_stack.push_back(
              LoopFrame{cf_idx, cf.loop_start.GetLoopID(), cf.loop_start.GetAddress()});
        }
      } else if (cf_op == ControlFlowOpcode::kLoopEnd) {
        has_any_loop = true;
        st.uses_aL = true;
        if (loop_stack.empty()) {
          loops_are_structured = false;
        } else {
          const LoopFrame top = loop_stack.back();
          loop_stack.pop_back();
          if (top.loop_id != cf.loop_end.GetLoopID() ||
              top.skip_addr != cf_idx + 1u ||
              cf.loop_end.GetAddress() != top.start_cf + 1u) {
            loops_are_structured = false;
          }
        }
      }
      if (cf_op == ControlFlowOpcode::kCondExecPred ||
          cf_op == ControlFlowOpcode::kCondExecPredEnd ||
          (cf_op == ControlFlowOpcode::kLoopEnd && cf.loop_end.IsPredicatedBreak()) ||
          (cf_op == ControlFlowOpcode::kCondCall && cf.cond_call.IsPredicated()) ||
          (cf_op == ControlFlowOpcode::kCondJmp && cf.cond_jmp.IsPredicated())) {
        st.uses_p0 = true;
      }
      if (IsCondExecEndOpcode(cf_op)) {
        st.has_cond_exec_end = true;
        if (!loop_stack.empty()) {
          loops_are_structured = false;
        }
      }
      if (cf_op == ControlFlowOpcode::kExecEnd && !loop_stack.empty()) {
        loops_are_structured = false;
      }

      uint32_t exec_addr = 0u;
      uint32_t exec_count = 0u;
      uint32_t seq = 0u;
      bool is_end = false;
      if (!ExtractExecFields(cf, exec_addr, exec_count, seq, is_end)) {
        continue;
      }
      for (uint32_t k = 0; k < exec_count; ++k, seq >>= 2u) {
        const uint32_t instr_idx = exec_addr + k;
        if (instr_idx >= total_triples) {
          error = "Exec instruction address exceeds microcode size";
          return false;
        }
        const uint32_t* ptr = input.host_ucode_dwords + static_cast<size_t>(instr_idx) * 3u;
        if ((seq & 1u) != 0u) {
          FetchInstruction fop{};
          std::memcpy(&fop, ptr, sizeof(fop));
          if (fop.IsPredicated()) {
            st.uses_p0 = true;
          }
          if (fop.GetOpcode() == FetchOpcode::kVertexFetch) {
            const uint32_t body_idx =
                instr_idx >= st.cf_pair_bound ? (instr_idx - st.cf_pair_bound) : 0u;
            const ResolvedVfetch vf =
                ResolveVertexFetch(fop.GetVertexFetch(), instr_idx, body_idx, patch_map,
                                   input.vertex_decl, input.override_stream0_stride_dwords,
                                   prev_full);
            BumpReg(st, vf.dst_reg);
            if (!vf.is_mini || vf.recompute_local_addr) {
              BumpReg(st, vf.src_reg);
            }
            if (((!vf.is_mini || vf.recompute_local_addr) && vf.src_rel) || vf.dst_rel) {
              st.uses_aL = true;
              st.uses_rel_temp = true;
            }
            st.uses_vfetch = true;
            if (vf.uses_memory) {
              if (vf.is_mini && !vf.recompute_local_addr && prev_full.valid &&
                  !prev_full.has_memory) {
                st.force_addr_instrs.insert(prev_full.instr_idx);
                used_vf_slots.insert(static_cast<uint8_t>(prev_full.vf_slot));
                prev_full.has_memory = true;
              }
              st.uses_bswap = true;
              const uint32_t fi = static_cast<uint32_t>(vf.format);
              if (fi < 64u) {
                st.uses_vf_fmt[fi] = true;
              }
              used_vf_slots.insert(static_cast<uint8_t>(vf.vf_slot));
            }
          } else {
            const TextureFetchInstruction& top = fop.GetTextureFetch();
            const FetchOpcode fcode = top.GetOpcode();
            BumpReg(st, top.GetSrcReg());
            if (top.IsSrcRelative() || top.IsDestRelative()) {
              st.uses_aL = true;
              st.uses_rel_temp = true;
            }
            if (fcode == FetchOpcode::kSetTextureLOD ||
                fcode == FetchOpcode::kSetTextureGradientsHorz ||
                fcode == FetchOpcode::kSetTextureGradientsVert) {
              st.uses_tex_lod_grad = true;
            } else {
              BumpReg(st, top.GetDest());
              if (fcode == FetchOpcode::kTextureFetch ||
                  fcode == FetchOpcode::kGetTextureComputedLOD ||
                  fcode == FetchOpcode::kGetTextureWeights) {
                if (RegisterSampler(st, static_cast<uint8_t>(top.GetFetchConstantIndex()),
                                    top.GetDimension(), error) < 0) {
                  return false;
                }
                if (top.GetDimension() == FetchOpDimension::kCube) {
                  st.uses_cube_dir = true;
                }
                if (!is_vs && fcode == FetchOpcode::kTextureFetch) {
                  st.uses_tex_swiz = true;
                }
                if (top.IsRegisterLODUsed() || top.HasRegisterGradients()) {
                  st.uses_tex_lod_grad = true;
                }
              }
            }
          }
        } else {
          AluInstruction aop{};
          std::memcpy(&aop, ptr, sizeof(aop));
          TrackAluHelpers(aop, st);
          if (aop.IsExport()) {
            const uint32_t exp = aop.GetVectorDest();
            const bool any_write =
                (aop.GetVectorWriteMask() | aop.GetScalarWriteMask()) != 0u ||
                aop.IsScalarDestRelative();
            if (is_vs) {
              if (exp == static_cast<uint32_t>(ExportRegister::kVSPosition)) {
                st.writes_pos = true;
              } else if (exp <= 15u && any_write) {
                st.exported_vs_regs.insert(static_cast<uint8_t>(exp));
              }
            } else {
              if (exp == static_cast<uint32_t>(ExportRegister::kPSDepth) && any_write) {
                st.writes_depth = true;
              } else if (exp <= 3u && any_write) {
                st.written_color_mask |= (1u << exp);
              }
            }
          } else {
            if (aop.GetVectorWriteMask() != 0u) {
              BumpReg(st, aop.GetVectorDest());
            }
            if (aop.GetScalarWriteMask() != 0u) {
              BumpReg(st, aop.GetScalarDest());
            }
          }
        }
      }
    }
  }

  if (!loop_stack.empty()) {
    loops_are_structured = false;
  }
  st.use_structured_loops = has_any_loop && !has_general_flow && loops_are_structured;

  if (used_vf_slots.size() > kMaxVfetchBuffers) {
    error = "Exceeded maximum of 8 unique vertex fetch buffer slots";
    return false;
  }
  for (uint8_t slot : used_vf_slots) {
    const uint32_t host = static_cast<uint32_t>(st.vfetch_buffers.size());
    st.vfetch_buffers.push_back(XenosUsedVfetchBinding{slot, static_cast<uint8_t>(host)});
    st.vf_slot_to_host[slot] = host;
  }

  if (!is_vs) {
    const bool param_gen_bit = ((input.sq_program_cntl >> 18u) & 1u) != 0u;
    const uint8_t pg_pos = static_cast<uint8_t>((input.sq_context_misc >> 8u) & 0xFFu);
    if (param_gen_bit && pg_pos < st.num_regs && pg_pos < 16u) {
      st.uses_param_gen = true;
      st.param_gen_pos = pg_pos;
    }
  }

  // Build VS outputs / PS inputs and sorted unique semantic_ids.
  std::set<uint8_t> sem_set;
  if (is_vs) {
    std::vector<InterpInfo> avail_outputs;
    std::set<uint8_t> seen_regs;
    for (const XenosInterpolatorBinding& b : input.interpolators) {
      if (b.reg_index >= 16u || !seen_regs.insert(b.reg_index).second) {
        continue;
      }
      const uint8_t sem =
          input.force_positional_interp ? static_cast<uint8_t>(80u + b.reg_index) : b.semantic_id;
      avail_outputs.push_back(InterpInfo{b.reg_index, sem, b.comp_mask});
    }
    if (input.interpolators.empty() && (input.no_remap || input.force_positional_interp)) {
      const uint32_t exp_count = std::min<uint32_t>(((input.sq_program_cntl >> 20u) & 0xFu) + 1u, 16u);
      for (uint32_t r = 0; r < exp_count; ++r) {
        const uint8_t sem = static_cast<uint8_t>(80u + r);
        avail_outputs.push_back(InterpInfo{static_cast<uint8_t>(r), sem, 0xFu});
      }
    }
    if (input.filter_vs_to_ps_semantics) {
      std::unordered_map<uint8_t, InterpInfo> sem_to_vs_out;
      for (const InterpInfo& info : avail_outputs) {
        sem_to_vs_out.try_emplace(info.semantic_id, info);
      }
      std::vector<uint8_t> req_sems = input.ps_required_semantics;
      std::sort(req_sems.begin(), req_sems.end());
      req_sems.erase(std::unique(req_sems.begin(), req_sems.end()), req_sems.end());
      for (uint8_t req : req_sems) {
        sem_set.insert(req);
        if (auto it = sem_to_vs_out.find(req); it != sem_to_vs_out.end()) {
          st.vs_outputs.push_back(it->second);
        } else {
          st.vs_extra_zeros.push_back(req);
        }
      }
    } else {
      for (const InterpInfo& info : avail_outputs) {
        st.vs_outputs.push_back(info);
        sem_set.insert(info.semantic_id);
      }
    }
  } else {
    std::set<uint8_t> seen_regs;
    for (const XenosInterpolatorBinding& b : input.interpolators) {
      if (b.reg_index >= 16u || (st.uses_param_gen && b.reg_index == st.param_gen_pos)) {
        continue;
      }
      if (!seen_regs.insert(b.reg_index).second) {
        continue;
      }
      const uint8_t sem =
          input.force_positional_interp ? static_cast<uint8_t>(80u + b.reg_index) : b.semantic_id;
      st.ps_inputs.push_back(InterpInfo{b.reg_index, sem, b.comp_mask});
      sem_set.insert(sem);
    }
    if (input.interpolators.empty() && (input.no_remap || input.force_positional_interp)) {
      const uint32_t max_in = std::min<uint32_t>(st.num_regs, 16u);
      for (uint32_t r = 0; r < max_in; ++r) {
        if (st.uses_param_gen && r == st.param_gen_pos) {
          continue;
        }
        const uint8_t sem = static_cast<uint8_t>(80u + r);
        st.ps_inputs.push_back(InterpInfo{static_cast<uint8_t>(r), sem, 0xFu});
        sem_set.insert(sem);
      }
    }
  }
  st.semantic_ids.assign(sem_set.begin(), sem_set.end());
  return true;
}

inline std::string FormatBoolCond(uint32_t bool_addr, bool want_true) {
  // Xenos bool constants span 0..127 (VS) and 128..255 (PS); each stage holds 4 uints.
  const uint32_t local = bool_addr & 127u;
  std::ostringstream s;
  s << "((bools[" << (local >> 5u) << "] >> " << (local & 31u) << "u) & 1u) "
    << (want_true ? "!= 0u" : "== 0u");
  return s.str();
}

inline std::string FormatRegIndex(uint32_t reg, bool rel, uint32_t num_regs) {
  if (!rel) {
    return std::to_string(std::min<uint32_t>(reg, num_regs - 1u));
  }
  std::ostringstream s;
  s << "clamp(" << reg << " + aL, 0, " << (num_regs - 1u) << ")";
  return s.str();
}

inline std::string FormatTempReg(uint32_t reg, bool rel, const PreScanState& st) {
  if (!st.uses_rel_temp) {
    return "r_" + std::to_string(std::min<uint32_t>(reg, st.num_regs - 1u));
  }
  return "r[" + FormatRegIndex(reg, rel, st.num_regs) + "]";
}

inline std::string FormatConstIndex(uint32_t reg, bool rel, bool use_a0, const PreScanState& st) {
  const uint32_t idx = reg & 0xFFu;
  if (!rel) {
    return std::to_string(st.remap_consts ? static_cast<uint32_t>(st.guest_to_packed[idx]) : idx);
  }
  std::ostringstream s;
  s << "clamp(" << idx << " + " << (use_a0 ? "a0" : "aL") << ", 0, 255)";
  return s.str();
}

inline std::string FormatSwizStr(uint32_t swiz, uint32_t count) {
  std::string s;
  for (uint32_t c = 0; c < count; ++c) {
    s.push_back(kCompChars[AluInstruction::GetSwizzledComponentIndex(swiz, c)]);
  }
  return s;
}

inline std::string FormatAluOperand(const AluInstruction& op,
                                    size_t idx,
                                    const PreScanState& st,
                                    bool force_scalar_comp,
                                    uint32_t scalar_comp_slot) {
  const bool is_temp = op.IsSrcTemp(idx);
  const uint32_t raw_reg = op.GetSrcReg(idx);
  std::string base;
  bool do_abs = false;
  if (is_temp) {
    const uint32_t ridx = AluInstruction::GetSrcTempReg(raw_reg);
    const bool rrel = AluInstruction::IsSrcTempRelative(raw_reg);
    do_abs = AluInstruction::IsSrcTempValueAbsolute(raw_reg);
    base = FormatTempReg(ridx, rrel, st);
  } else {
    const bool crel = op.IsSrcConstAddressed(idx);
    do_abs = op.HasAbsConstants();
    base = "c[" + FormatConstIndex(raw_reg, crel, op.IsConstAddressRegisterRelative(), st) + "]";
  }

  const uint32_t swiz = op.GetSrcSwizzle(idx);
  std::string val = base;
  if (force_scalar_comp) {
    val += ".";
    val.push_back(kCompChars[AluInstruction::GetSwizzledComponentIndex(swiz, scalar_comp_slot)]);
  } else if (swiz != 0u) {
    val += "." + FormatSwizStr(swiz, 4u);
  }

  // Apply abs before negate per Xenos operand modifier semantics.
  if (do_abs) {
    val = "abs(" + val + ")";
  }
  if (op.IsSrcNegated(idx)) {
    val = "-(" + val + ")";
  }
  return val;
}

inline std::string FormatExecCond(const ControlFlowInstruction& cf, bool& out_has_cond) {
  const ControlFlowOpcode op = cf.GetOpcode();
  if (op == ControlFlowOpcode::kCondExec || op == ControlFlowOpcode::kCondExecEnd ||
      op == ControlFlowOpcode::kCondExecPredClean ||
      op == ControlFlowOpcode::kCondExecPredCleanEnd) {
    out_has_cond = true;
    return FormatBoolCond(cf.cond_exec.GetBoolAddress(), cf.cond_exec.GetCondition());
  }
  if (op == ControlFlowOpcode::kCondExecPred || op == ControlFlowOpcode::kCondExecPredEnd) {
    out_has_cond = true;
    return cf.cond_exec_pred.GetCondition() ? "p0" : "!p0";
  }
  out_has_cond = false;
  return "";
}

template <typename CfInst>
inline std::string FormatCfBranchCond(const CfInst& inst) {
  if (inst.IsUnconditional()) {
    return "true";
  }
  if (inst.IsPredicated()) {
    return inst.GetCondition() ? "p0" : "!p0";
  }
  return FormatBoolCond(inst.GetBoolAddress(), inst.GetCondition());
}

inline bool FindSubroutineEnd(const std::vector<ControlFlowInstruction>& cfs,
                              uint32_t callee,
                              uint32_t& out_sub_end,
                              bool& out_has_early_return) {
  out_sub_end = 0u;
  out_has_early_return = false;
  const uint32_t cf_count = static_cast<uint32_t>(cfs.size());
  if (callee >= cf_count) {
    return false;
  }
  uint32_t loop_nesting = 0u;
  uint32_t max_target = callee;
  for (uint32_t idx = callee; idx < cf_count; ++idx) {
    const ControlFlowInstruction& cf = cfs[idx];
    const ControlFlowOpcode op = cf.GetOpcode();
    if (op == ControlFlowOpcode::kLoopStart) {
      const uint32_t skip = cf.loop_start.GetAddress();
      if (skip <= idx || skip > cf_count) {
        return false;
      }
      ++loop_nesting;
      if (skip > max_target) {
        max_target = skip;
      }
    } else if (op == ControlFlowOpcode::kLoopEnd) {
      if (loop_nesting == 0u) {
        return false;
      }
      --loop_nesting;
    } else if (op == ControlFlowOpcode::kCondJmp) {
      const uint32_t target = cf.cond_jmp.GetAddress();
      if (target <= idx || target > cf_count) {
        return false;
      }
      if (target > max_target) {
        max_target = target;
      }
    } else if (op == ControlFlowOpcode::kReturn) {
      if (loop_nesting > 0u) {
        return false;
      }
      if (idx < max_target) {
        out_has_early_return = true;
      } else {
        out_sub_end = idx;
        return true;
      }
    }
  }
  return false;
}

struct DagNode {
  uint32_t succ[2]{};
  uint32_t succ_count = 0u;
};

struct DagDfsFrame {
  uint32_t node = 0u;
  uint32_t next_succ = 0u;
};

inline bool BuildAcyclicDagIpdom(const std::vector<ControlFlowInstruction>& cfs,
                                 std::vector<uint32_t>& out_ipdom,
                                 uint32_t& out_exit_pc) {
  const uint32_t n = static_cast<uint32_t>(cfs.size());
  if (n == 0u) {
    return false;
  }
  const uint32_t kExit = n;
  out_exit_pc = kExit;

  std::vector<DagNode> nodes(n + 1u);
  std::vector<uint8_t> state(n + 1u, 0u);  // 0=unvisited, 1=visiting, 2=visited
  std::vector<uint32_t> postorder;
  postorder.reserve(n + 1u);

  auto build_node_succs = [&](uint32_t u) -> bool {
    if (u == kExit) {
      nodes[u].succ_count = 0u;
      return true;
    }
    const ControlFlowInstruction& cf = cfs[u];
    const ControlFlowOpcode op = cf.GetOpcode();
    if (IsIgnorableCfOpcode(op)) {
      nodes[u].succ[0] = u + 1u;
      nodes[u].succ_count = 1u;
      return true;
    }
    uint32_t exec_addr = 0u;
    uint32_t exec_count = 0u;
    uint32_t seq = 0u;
    bool is_end = false;
    if (ExtractExecFields(cf, exec_addr, exec_count, seq, is_end)) {
      bool has_cond = false;
      (void)FormatExecCond(cf, has_cond);
      if (is_end) {
        if (!has_cond) {
          nodes[u].succ[0] = kExit;
          nodes[u].succ_count = 1u;
        } else {
          const uint32_t ft = u + 1u;
          nodes[u].succ[0] = ft;
          nodes[u].succ_count = 1u;
          if (ft != kExit) {
            nodes[u].succ[1] = kExit;
            nodes[u].succ_count = 2u;
          }
        }
      } else {
        nodes[u].succ[0] = u + 1u;
        nodes[u].succ_count = 1u;
      }
      return true;
    }
    if (op == ControlFlowOpcode::kCondJmp) {
      const uint32_t target = cf.cond_jmp.GetAddress();
      if (target > n) {
        return false;
      }
      if (cf.cond_jmp.IsUnconditional()) {
        nodes[u].succ[0] = target;
        nodes[u].succ_count = 1u;
      } else {
        const uint32_t ft = u + 1u;
        nodes[u].succ[0] = ft;
        nodes[u].succ_count = 1u;
        if (target != ft) {
          nodes[u].succ[1] = target;
          nodes[u].succ_count = 2u;
        }
      }
      return true;
    }
    return false;
  };

  if (!build_node_succs(0u)) {
    return false;
  }
  std::vector<DagDfsFrame> dfs_stack;
  dfs_stack.reserve(std::min<uint32_t>(n + 1u, 256u));
  state[0u] = 1u;
  dfs_stack.push_back(DagDfsFrame{0u, 0u});

  while (!dfs_stack.empty()) {
    DagDfsFrame& top = dfs_stack.back();
    const uint32_t u = top.node;
    if (top.next_succ < nodes[u].succ_count) {
      const uint32_t v = nodes[u].succ[top.next_succ++];
      if (state[v] == 1u) {
        return false;
      }
      if (state[v] == 0u) {
        if (!build_node_succs(v)) {
          return false;
        }
        state[v] = 1u;
        dfs_stack.push_back(DagDfsFrame{v, 0u});
      }
    } else {
      state[u] = 2u;
      postorder.push_back(u);
      dfs_stack.pop_back();
    }
  }

  if (state[kExit] != 2u || postorder.empty() || postorder[0] != kExit) {
    return false;
  }

  std::vector<uint32_t> po_idx(n + 1u, 0xFFFFFFFFu);
  for (uint32_t i = 0u; i < static_cast<uint32_t>(postorder.size()); ++i) {
    po_idx[postorder[i]] = i;
  }

  out_ipdom.assign(n + 1u, kExit);
  out_ipdom[kExit] = kExit;
  for (uint32_t u : postorder) {
    if (u == kExit) {
      continue;
    }
    const DagNode& dn = nodes[u];
    if (dn.succ_count == 0u) {
      return false;
    }
    uint32_t d = dn.succ[0];
    for (uint32_t si = 1u; si < dn.succ_count; ++si) {
      uint32_t a = d;
      uint32_t b = dn.succ[si];
      while (a != b) {
        while (po_idx[a] > po_idx[b]) {
          a = out_ipdom[a];
        }
        while (po_idx[b] > po_idx[a]) {
          b = out_ipdom[b];
        }
      }
      d = a;
    }
    out_ipdom[u] = d;
  }
  return true;
}

struct StaticConstUsage {
  bool ok = false;
  bool has_const = false;
  bool has_dynamic_const = false;
  uint32_t max_reg = 0u;
  bool used[256]{};
};

inline StaticConstUsage ScanStaticConstUsage(const uint32_t* host_ucode_dwords,
                                             uint32_t ucode_dword_count) noexcept {
  StaticConstUsage out;
  if (host_ucode_dwords == nullptr || ucode_dword_count < 3u) {
    return out;
  }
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
          return out;
        }
        if ((seq & 1u) != 0u) {
          continue;
        }
        const uint32_t* ptr = host_ucode_dwords + static_cast<size_t>(instr_idx) * 3u;
        AluInstruction aop{};
        std::memcpy(&aop, ptr, sizeof(aop));
        if (aop.IsConst0Addressed() || aop.IsConst1Addressed()) {
          out.has_dynamic_const = true;
          return out;
        }
        const AluVectorOpcode vop = aop.GetVectorOpcode();
        const AluScalarOpcode sop = aop.GetScalarOpcode();
        const bool do_vec = (aop.GetVectorWriteMask() != 0u) || VecOpChangesState(vop);
        const bool do_sca = (aop.GetScalarWriteMask() != 0u) || ScaOpUpdatesPs(sop);
        if (do_vec) {
          const uint32_t vcnt = GetVecOpCount(vop);
          for (uint32_t s = 1u; s <= vcnt; ++s) {
            if (!aop.IsSrcTemp(s)) {
              const uint32_t reg = aop.GetSrcReg(s) & 0xFFu;
              out.used[reg] = true;
              out.has_const = true;
              if (reg > out.max_reg) {
                out.max_reg = reg;
              }
            }
          }
        }
        if (do_sca && sop != AluScalarOpcode::kRetainPrev && sop != AluScalarOpcode::kSetpClr) {
          if (ScaOpIsConstReg(sop) || !aop.IsSrcTemp(3u)) {
            const uint32_t reg = aop.GetSrcReg(3u) & 0xFFu;
            out.used[reg] = true;
            out.has_const = true;
            if (reg > out.max_reg) {
              out.max_reg = reg;
            }
          }
        }
      }
    }
  }
  out.ok = true;
  return out;
}

}  // namespace doa4::native_render::ucode_detail
