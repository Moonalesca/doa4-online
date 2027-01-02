// Pure >60 FPS policy, prediction constant extraction/patching, and stateful RT analysis helpers
// for the doa4_native renderer. Standalone C++23 header with zero SDL or Win32 dependencies;
// POSIX-testable with -DREX_UNLOCKED_HOST_TEST=1.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <span>
#include <type_traits>
#include <vector>

#include <rex/gpu/unlocked/mode.h>
#include <rex/gpu/unlocked/pacing.h>
#include <rex/gpu/unlocked/pairing.h>
#include <rex/gpu/unlocked/predict_math.h>
#include <rex/gpu/unlocked/scene.h>

#include "render/doa4_native_3d.h"
#include "render/doa4_native_config.h"
#include "render/doa4_native_ucode_common.h"

namespace doa4::native_render {

inline constexpr uint32_t kMaxNativeExtraPasses = 5u;
inline constexpr float kNativeCameraCutThreshold = 3.0f;
inline constexpr float kNativeDrawStepThreshold = 2.0f;

// Xenos float4 register index corresponding to each bit in DrawConsts::used (7 x 4x4 groups):
//   0..3:   c21-c24 (rigid MVP / main camera VP)
//   4..7:   c50-c53 (bone 0 world matrix)
//   8..11:  c54-c57 (bone 1 world matrix)
//   12..15: c58-c61 (bone 2 world matrix)
//   16..19: c62-c65 (bone 3 world matrix)
//   20..23: c29-c32 (skinned / reflection / world-space camera VP)
//   24..27: c12-c15 (shadow-map MVP)
inline constexpr uint32_t kPredXenosRegIndices[rex::gpu::unlocked::kPredRegCount] = {
    21u, 22u, 23u, 24u,  //
    50u, 51u, 52u, 53u,  //
    54u, 55u, 56u, 57u,  //
    58u, 59u, 60u, 61u,  //
    62u, 63u, 64u, 65u,  //
    29u, 30u, 31u, 32u,  //
    12u, 13u, 14u, 15u,  //
};

// VSync-only displays below 90 Hz cannot present intermediate predicted frames without blocking
// the 60 Hz guest cadence; >= 90 Hz VSync-only displays (e.g. 120 Hz ProMotion / 144 Hz Wayland)
// stay active with extra passes clamped to floor(display_hz / 60) - 1.
constexpr bool ShouldStandDownForNativeVsync(NativePresentMode mode, float display_hz) noexcept {
  return mode == NativePresentMode::kVsync && !(display_hz >= 90.0f);
}

// Stand down >60 FPS predicted sub-frames whenever the window is unfocused, minimized, or
// occluded so background windows (e.g. while switching to OBS/Discord) keep smooth 60 Hz real
// presentation without hammering 240+ FPS predicted presents into DWM or capture hooks.
constexpr bool ShouldStandDownPredictionForWindowState(bool focused,
                                                       bool minimized,
                                                       bool occluded) noexcept {
  return !focused || minimized || occluded;
}

inline constexpr double kSubmitStallFenceDiscardMs = 2.0;

// When a swapchain fence is already signaled on return from SDL_SubmitGPUCommandBufferAndAcquireFence,
// a long CPU submit stall (e.g. OBS/DWM blocking IDXGISwapChain::Present) makes the submit-to-return
// wall duration an upper bound contaminated by CPU blocking rather than true GPU execution time.
// Fast GPUs whose non-blocking Present returns within kSubmitStallFenceDiscardMs still record valid
// GPU samples; stalled submits discard the GPU sample instead of poisoning BudgetGuard EWMAs.
constexpr bool ShouldObserveImmediateFenceWallMs(double submit_cpu_ms) noexcept {
  return submit_cpu_ms >= 0.0 && submit_cpu_ms <= kSubmitStallFenceDiscardMs;
}

// Computes the target number of predicted extra passes per 60 Hz simulation tick.
inline uint32_t ComputeNativeTargetExtraPasses(rex::gpu::unlocked::Rate rate,
                                               NativePresentMode mode,
                                               float display_hz) noexcept {
  if (rate == rex::gpu::unlocked::Rate::k60) {
    return 0u;
  }
  if (ShouldStandDownForNativeVsync(mode, display_hz)) {
    return 0u;
  }
  const uint32_t base = rex::gpu::unlocked::TargetExtraPasses(rate);
  uint32_t hz_extra = 0u;
  if (std::isfinite(display_hz) && display_hz >= 60.0f) {
    const float max_hz = 60.0f * static_cast<float>(kMaxNativeExtraPasses + 1u);
    const float clamped_hz = std::min(display_hz, max_hz);
    const float rounded_hz = std::floor(clamped_hz + 1.0f);
    const uint32_t mult = static_cast<uint32_t>(rounded_hz / 60.0f);
    hz_extra = (mult > 1u) ? (mult - 1u) : 0u;
  }
  if (mode == NativePresentMode::kVsync) {
    if (rate == rex::gpu::unlocked::Rate::kUnlocked) {
      return std::min(hz_extra, kMaxNativeExtraPasses);
    }
    return std::min(std::min(base, hz_extra), kMaxNativeExtraPasses);
  }
  if (rate == rex::gpu::unlocked::Rate::kUnlocked) {
    return std::min(std::max(base, hz_extra), kMaxNativeExtraPasses);
  }
  return std::min(base, kMaxNativeExtraPasses);
}

inline constexpr uint16_t kInvalidPredRegSlot = 0xFFFFu;

// Maps each of the 28 predicted Xenos VS registers (c12-15, c21-24, c29-32, c50-65) to its
// float4 slot index inside a compacted constant pool (`const_ranges`), or identity register index
// when `const_ranges` is empty (uncompacted layout). Unmapped registers receive kInvalidPredRegSlot.
inline void BuildPredRegPackedSlots(
    std::span<const XenosConstSlotRange> const_ranges,
    std::array<uint16_t, rex::gpu::unlocked::kPredRegCount>& out_slots) noexcept {
  if (const_ranges.empty()) {
    for (uint32_t r = 0u; r < rex::gpu::unlocked::kPredRegCount; ++r) {
      out_slots[r] = static_cast<uint16_t>(kPredXenosRegIndices[r]);
    }
    return;
  }
  out_slots.fill(kInvalidPredRegSlot);
  for (uint32_t r = 0u; r < rex::gpu::unlocked::kPredRegCount; ++r) {
    const uint32_t reg = kPredXenosRegIndices[r];
    uint32_t packed = 0u;
    for (const XenosConstSlotRange& range : const_ranges) {
      const uint32_t start = static_cast<uint32_t>(range.guest_start);
      const uint32_t end = start + static_cast<uint32_t>(range.count);
      if (reg >= start && reg < end) {
        out_slots[r] = static_cast<uint16_t>(packed + (reg - start));
        break;
      }
      packed += static_cast<uint32_t>(range.count);
    }
  }
}

// Builds the 28-bit DrawConsts::used bitmask from a vertex shader's compacted const_ranges,
// or from its uncompacted const_vec4_count when const_ranges is empty.
inline uint32_t ComputePredRegUsedMask(std::span<const XenosConstSlotRange> const_ranges,
                                       uint32_t const_vec4_count) noexcept {
  uint32_t mask = 0u;
  if (!const_ranges.empty()) {
    for (uint32_t bit = 0u; bit < rex::gpu::unlocked::kPredRegCount; ++bit) {
      const uint32_t reg = kPredXenosRegIndices[bit];
      for (const XenosConstSlotRange& r : const_ranges) {
        const uint32_t start = static_cast<uint32_t>(r.guest_start);
        const uint32_t end = start + static_cast<uint32_t>(r.count);
        if (reg >= start && reg < end) {
          mask |= (1u << bit);
          break;
        }
      }
    }
  } else {
    for (uint32_t bit = 0u; bit < rex::gpu::unlocked::kPredRegCount; ++bit) {
      if (kPredXenosRegIndices[bit] < const_vec4_count) {
        mask |= (1u << bit);
      }
    }
  }
  return mask;
}

// Builds the exact 28-bit DrawConsts::used bitmask from ScanStaticConstUsage (matching Xenos
// Shader::ConstantRegisterMap::GetPackedFloatConstantIndex). Unlike compacted const_ranges,
// this never marks unused registers when packed_vec4_count == full_vec4_count or when a shader
// reads zero float constants.
inline uint32_t ComputePredRegUsedMaskFromStaticUsage(
    const ucode_detail::StaticConstUsage& usage) noexcept {
  if (usage.has_dynamic_const) {
    return (1u << rex::gpu::unlocked::kPredRegCount) - 1u;
  }
  if (!usage.ok || !usage.has_const) {
    return 0u;
  }
  uint32_t mask = 0u;
  for (uint32_t bit = 0u; bit < rex::gpu::unlocked::kPredRegCount; ++bit) {
    const uint32_t reg = kPredXenosRegIndices[bit];
    if (reg < 256u && usage.used[reg]) {
      mask |= (1u << bit);
    }
  }
  return mask;
}

inline uint32_t ComputePredRegUsedMaskFromUcode(const uint32_t* host_ucode_dwords,
                                                uint32_t ucode_dword_count) noexcept {
  return ComputePredRegUsedMaskFromStaticUsage(
      ucode_detail::ScanStaticConstUsage(host_ucode_dwords, ucode_dword_count));
}

// Compact Xenos control-flow program for evaluating the exact active 28-bit predicted VS constant
// register mask for a given draw's vs_bools[4] (e.g. DOA4's 4-bone character uber-shader branching
// on b16/b17/b18 between 1-bone rigid c21-24 and 2/3/4-bone skinned c50-65 + c29-32).
struct NativePredRegCfOp {
  enum class Kind : uint8_t {
    kPassThrough = 0,   // NOP / ALLOC / MARKVSFETCHDONE / LOOP_START / LOOP_END
    kExec = 1,          // Unconditional EXEC / EXEC_END
    kCondExecBool = 2,  // Bool-conditioned EXEC / EXEC_END
    kCondExecPred = 3,  // p0-predicated EXEC (conservative: always scanned & falls through)
    kJumpUncond = 4,    // Unconditional JMP to target
    kJumpBool = 5,      // Bool-conditioned JMP to target
    kJumpPred = 6,      // p0-predicated JMP (conservative: both target & fallthrough)
    kCallUncond = 7,    // Unconditional CALL to target
    kCallBool = 8,      // Bool-conditioned CALL to target
    kCallPred = 9,      // p0-predicated CALL (conservative: both target & fallthrough)
    kReturn = 10,       // RET (stops current path; caller queues fallthrough)
  };
  Kind kind = Kind::kPassThrough;
  uint8_t bool_local = 0u;  // bool_addr & 127u
  uint8_t want_true = 0u;   // 0 or 1
  uint8_t is_end = 0u;      // 0 or 1
  uint16_t target = 0u;     // CF instruction target index
  uint32_t pred_mask = 0u;  // 28-bit predicted register mask read by this EXEC
};

inline constexpr uint32_t kMaxPredRegCfOps = 512u;

struct NativePredRegCfProgram {
  uint32_t static_mask = 0u;
  bool has_bool_dep = false;
  bool has_dynamic_const = false;
  uint32_t bool_dep_mask[4]{};
  std::vector<NativePredRegCfOp> ops;
};

namespace pred_cf_detail {

inline uint32_t MapXenosRegToPredBit(uint32_t reg) noexcept {
  for (uint32_t bit = 0u; bit < rex::gpu::unlocked::kPredRegCount; ++bit) {
    if (kPredXenosRegIndices[bit] == reg) {
      return 1u << bit;
    }
  }
  return 0u;
}

inline bool EvalBoolConst(uint8_t bool_local, uint8_t want_true, const uint32_t vs_bools[4]) noexcept {
  const uint32_t bit_val = (vs_bools[bool_local >> 5u] >> (bool_local & 31u)) & 1u;
  return bit_val == static_cast<uint32_t>(want_true);
}

inline uint32_t EvalCfOps(const std::vector<NativePredRegCfOp>& ops,
                          const uint32_t* vs_bools) noexcept {
  const uint32_t n = static_cast<uint32_t>(ops.size());
  if (n == 0u || n > kMaxPredRegCfOps) {
    return 0u;
  }
  uint8_t visited[kMaxPredRegCfOps]{};
  uint16_t stack[kMaxPredRegCfOps]{};
  uint32_t sp = 0u;
  auto push_pc = [&](uint32_t pc) noexcept {
    if (pc < n && !visited[pc] && sp < kMaxPredRegCfOps) {
      visited[pc] = 1u;
      stack[sp++] = static_cast<uint16_t>(pc);
    }
  };
  push_pc(0u);
  uint32_t mask = 0u;
  while (sp > 0u) {
    const uint32_t pc = static_cast<uint32_t>(stack[--sp]);
    const NativePredRegCfOp& op = ops[pc];
    switch (op.kind) {
      case NativePredRegCfOp::Kind::kPassThrough:
        push_pc(pc + 1u);
        break;
      case NativePredRegCfOp::Kind::kExec:
        mask |= op.pred_mask;
        if (!op.is_end) {
          push_pc(pc + 1u);
        }
        break;
      case NativePredRegCfOp::Kind::kCondExecBool:
        if (vs_bools == nullptr) {
          mask |= op.pred_mask;
          push_pc(pc + 1u);
        } else if (EvalBoolConst(op.bool_local, op.want_true, vs_bools)) {
          mask |= op.pred_mask;
          if (!op.is_end) {
            push_pc(pc + 1u);
          }
        } else {
          push_pc(pc + 1u);
        }
        break;
      case NativePredRegCfOp::Kind::kCondExecPred:
        mask |= op.pred_mask;
        push_pc(pc + 1u);
        break;
      case NativePredRegCfOp::Kind::kJumpUncond:
        push_pc(op.target);
        break;
      case NativePredRegCfOp::Kind::kJumpBool:
        if (vs_bools == nullptr) {
          push_pc(pc + 1u);
          push_pc(op.target);
        } else {
          push_pc(EvalBoolConst(op.bool_local, op.want_true, vs_bools) ? op.target : (pc + 1u));
        }
        break;
      case NativePredRegCfOp::Kind::kJumpPred:
        push_pc(pc + 1u);
        push_pc(op.target);
        break;
      case NativePredRegCfOp::Kind::kCallUncond:
      case NativePredRegCfOp::Kind::kCallPred:
        push_pc(pc + 1u);
        push_pc(op.target);
        break;
      case NativePredRegCfOp::Kind::kCallBool:
        push_pc(pc + 1u);
        if (vs_bools == nullptr || EvalBoolConst(op.bool_local, op.want_true, vs_bools)) {
          push_pc(op.target);
        }
        break;
      case NativePredRegCfOp::Kind::kReturn:
        break;
    }
  }
  return mask;
}

}  // namespace pred_cf_detail

inline NativePredRegCfProgram BuildPredRegCfProgramFromUcode(const uint32_t* host_ucode_dwords,
                                                             uint32_t ucode_dword_count) {
  NativePredRegCfProgram prog{};
  if (host_ucode_dwords == nullptr || ucode_dword_count < 3u) {
    return prog;
  }
  const uint32_t total_triples = ucode_dword_count / 3u;
  uint32_t cf_pair_bound = total_triples;
  for (uint32_t i = 0u; i < cf_pair_bound; ++i) {
    ucode_detail::ControlFlowInstruction ab[2]{};
    ucode_detail::UnpackControlFlowInstructions(host_ucode_dwords + static_cast<size_t>(i) * 3u,
                                                ab);
    for (uint32_t j = 0u; j < 2u; ++j) {
      uint32_t exec_addr = 0u;
      uint32_t exec_count = 0u;
      uint32_t seq = 0u;
      bool is_end = false;
      if (ucode_detail::ExtractExecFields(ab[j], exec_addr, exec_count, seq, is_end) &&
          exec_count > 0u) {
        cf_pair_bound = std::min(cf_pair_bound, exec_addr);
      }
    }
  }
  const uint32_t cf_count = cf_pair_bound * 2u;
  if (cf_count == 0u || cf_count > kMaxPredRegCfOps) {
    prog.static_mask = ComputePredRegUsedMaskFromUcode(host_ucode_dwords, ucode_dword_count);
    return prog;
  }

  prog.ops.resize(cf_count);
  for (uint32_t i = 0u; i < cf_pair_bound; ++i) {
    ucode_detail::ControlFlowInstruction ab[2]{};
    ucode_detail::UnpackControlFlowInstructions(host_ucode_dwords + static_cast<size_t>(i) * 3u,
                                                ab);
    for (uint32_t j = 0u; j < 2u; ++j) {
      const uint32_t pc = i * 2u + j;
      const ucode_detail::ControlFlowInstruction& cf = ab[j];
      const ucode_detail::ControlFlowOpcode cf_op = cf.GetOpcode();
      NativePredRegCfOp out_op{};

      uint32_t exec_addr = 0u;
      uint32_t exec_count = 0u;
      uint32_t seq = 0u;
      bool is_end = false;
      if (ucode_detail::ExtractExecFields(cf, exec_addr, exec_count, seq, is_end)) {
        uint32_t exec_mask = 0u;
        for (uint32_t k = 0u; k < exec_count; ++k, seq >>= 2u) {
          const uint32_t instr_idx = exec_addr + k;
          if (instr_idx >= total_triples) {
            prog.ops.clear();
            prog.static_mask = 0u;
            return prog;
          }
          if ((seq & 1u) != 0u) {
            continue;
          }
          const uint32_t* ptr = host_ucode_dwords + static_cast<size_t>(instr_idx) * 3u;
          ucode_detail::AluInstruction aop{};
          std::memcpy(&aop, ptr, sizeof(aop));
          if (aop.IsConst0Addressed() || aop.IsConst1Addressed()) {
            prog.ops.clear();
            prog.has_dynamic_const = true;
            prog.static_mask = (1u << rex::gpu::unlocked::kPredRegCount) - 1u;
            return prog;
          }
          const ucode_detail::AluVectorOpcode vop = aop.GetVectorOpcode();
          const ucode_detail::AluScalarOpcode sop = aop.GetScalarOpcode();
          const bool do_vec =
              (aop.GetVectorWriteMask() != 0u) || ucode_detail::VecOpChangesState(vop);
          const bool do_sca =
              (aop.GetScalarWriteMask() != 0u) || ucode_detail::ScaOpUpdatesPs(sop);
          if (do_vec) {
            const uint32_t vcnt = ucode_detail::GetVecOpCount(vop);
            for (uint32_t s = 1u; s <= vcnt; ++s) {
              if (!aop.IsSrcTemp(s)) {
                exec_mask |= pred_cf_detail::MapXenosRegToPredBit(aop.GetSrcReg(s) & 0xFFu);
              }
            }
          }
          if (do_sca && sop != ucode_detail::AluScalarOpcode::kRetainPrev &&
              sop != ucode_detail::AluScalarOpcode::kSetpClr) {
            if (ucode_detail::ScaOpIsConstReg(sop) || !aop.IsSrcTemp(3u)) {
              exec_mask |= pred_cf_detail::MapXenosRegToPredBit(aop.GetSrcReg(3u) & 0xFFu);
            }
          }
        }
        out_op.pred_mask = exec_mask;
        out_op.is_end = is_end ? 1u : 0u;
        if (cf_op == ucode_detail::ControlFlowOpcode::kExec ||
            cf_op == ucode_detail::ControlFlowOpcode::kExecEnd) {
          out_op.kind = NativePredRegCfOp::Kind::kExec;
        } else if (cf_op == ucode_detail::ControlFlowOpcode::kCondExecPred ||
                   cf_op == ucode_detail::ControlFlowOpcode::kCondExecPredEnd) {
          out_op.kind = NativePredRegCfOp::Kind::kCondExecPred;
        } else {
          out_op.kind = NativePredRegCfOp::Kind::kCondExecBool;
          out_op.bool_local = static_cast<uint8_t>(cf.cond_exec.GetBoolAddress() & 127u);
          out_op.want_true = cf.cond_exec.GetCondition() ? 1u : 0u;
        }
      } else if (cf_op == ucode_detail::ControlFlowOpcode::kCondJmp) {
        const uint32_t target = cf.cond_jmp.GetAddress();
        out_op.target = static_cast<uint16_t>(std::min<uint32_t>(target, cf_count));
        if (cf.cond_jmp.IsUnconditional()) {
          out_op.kind = NativePredRegCfOp::Kind::kJumpUncond;
        } else if (cf.cond_jmp.IsPredicated()) {
          out_op.kind = NativePredRegCfOp::Kind::kJumpPred;
        } else {
          out_op.kind = NativePredRegCfOp::Kind::kJumpBool;
          out_op.bool_local = static_cast<uint8_t>(cf.cond_jmp.GetBoolAddress() & 127u);
          out_op.want_true = cf.cond_jmp.GetCondition() ? 1u : 0u;
        }
      } else if (cf_op == ucode_detail::ControlFlowOpcode::kCondCall) {
        const uint32_t target = cf.cond_call.GetAddress();
        out_op.target = static_cast<uint16_t>(std::min<uint32_t>(target, cf_count));
        if (cf.cond_call.IsUnconditional()) {
          out_op.kind = NativePredRegCfOp::Kind::kCallUncond;
        } else if (cf.cond_call.IsPredicated()) {
          out_op.kind = NativePredRegCfOp::Kind::kCallPred;
        } else {
          out_op.kind = NativePredRegCfOp::Kind::kCallBool;
          out_op.bool_local = static_cast<uint8_t>(cf.cond_call.GetBoolAddress() & 127u);
          out_op.want_true = cf.cond_call.GetCondition() ? 1u : 0u;
        }
      } else if (cf_op == ucode_detail::ControlFlowOpcode::kReturn) {
        out_op.kind = NativePredRegCfOp::Kind::kReturn;
      } else {
        out_op.kind = NativePredRegCfOp::Kind::kPassThrough;
      }
      prog.ops[pc] = out_op;
    }
  }

  prog.static_mask = pred_cf_detail::EvalCfOps(prog.ops, nullptr);
  if (prog.static_mask == 0u) {
    prog.ops.clear();
    return prog;
  }

  // Backward may/must predicted-register reachability over prog.ops to find the exact subset of
  // vs_bools bits that can affect which predicted registers are read (filtering out lighting/fog
  // bools so per-draw caching stays small and fast).
  uint32_t may_reach[kMaxPredRegCfOps + 1u]{};
  uint32_t must_reach[kMaxPredRegCfOps + 1u]{};
  for (uint32_t pc = 0u; pc < cf_count; ++pc) {
    must_reach[pc] = prog.static_mask;
  }
  must_reach[cf_count] = 0u;
  for (uint32_t iter = 0u; iter < cf_count + 2u; ++iter) {
    bool changed = false;
    for (uint32_t pc = cf_count; pc-- > 0u;) {
      const NativePredRegCfOp& op = prog.ops[pc];
      const uint32_t ft = pc + 1u;
      uint32_t new_may = 0u;
      uint32_t new_must = 0u;
      switch (op.kind) {
        case NativePredRegCfOp::Kind::kPassThrough:
          new_may = may_reach[ft];
          new_must = must_reach[ft];
          break;
        case NativePredRegCfOp::Kind::kExec:
          new_may = op.pred_mask | (op.is_end ? 0u : may_reach[ft]);
          new_must = op.pred_mask | (op.is_end ? 0u : must_reach[ft]);
          break;
        case NativePredRegCfOp::Kind::kCondExecBool: {
          const uint32_t taken_may = op.pred_mask | (op.is_end ? 0u : may_reach[ft]);
          const uint32_t taken_must = op.pred_mask | (op.is_end ? 0u : must_reach[ft]);
          new_may = taken_may | may_reach[ft];
          new_must = taken_must & must_reach[ft];
          break;
        }
        case NativePredRegCfOp::Kind::kCondExecPred:
          new_may = op.pred_mask | may_reach[ft];
          new_must = op.pred_mask | must_reach[ft];
          break;
        case NativePredRegCfOp::Kind::kJumpUncond:
          new_may = may_reach[op.target];
          new_must = must_reach[op.target];
          break;
        case NativePredRegCfOp::Kind::kJumpBool:
          new_may = may_reach[ft] | may_reach[op.target];
          new_must = must_reach[ft] & must_reach[op.target];
          break;
        case NativePredRegCfOp::Kind::kJumpPred:
          new_may = may_reach[ft] | may_reach[op.target];
          new_must = must_reach[ft] | must_reach[op.target];
          break;
        case NativePredRegCfOp::Kind::kCallUncond:
        case NativePredRegCfOp::Kind::kCallPred:
          new_may = may_reach[ft] | may_reach[op.target];
          new_must = must_reach[ft] | must_reach[op.target];
          break;
        case NativePredRegCfOp::Kind::kCallBool:
          new_may = may_reach[ft] | may_reach[op.target];
          new_must = must_reach[ft];
          break;
        case NativePredRegCfOp::Kind::kReturn:
          new_may = 0u;
          new_must = 0u;
          break;
      }
      if (new_may != may_reach[pc] || new_must != must_reach[pc]) {
        may_reach[pc] = new_may;
        must_reach[pc] = new_must;
        changed = true;
      }
    }
    if (!changed) {
      break;
    }
  }

  for (uint32_t pc = 0u; pc < cf_count; ++pc) {
    const NativePredRegCfOp& op = prog.ops[pc];
    const uint32_t ft = pc + 1u;
    bool affects = false;
    if (op.kind == NativePredRegCfOp::Kind::kCondExecBool) {
      affects = (op.pred_mask != 0u) || (op.is_end && may_reach[ft] != 0u);
    } else if (op.kind == NativePredRegCfOp::Kind::kJumpBool) {
      affects = (may_reach[ft] != may_reach[op.target]) ||
                (may_reach[ft] != must_reach[ft]) ||
                (may_reach[op.target] != must_reach[op.target]);
    } else if (op.kind == NativePredRegCfOp::Kind::kCallBool) {
      affects = (may_reach[op.target] != 0u);
    }
    if (affects) {
      prog.bool_dep_mask[op.bool_local >> 5u] |= (1u << (op.bool_local & 31u));
      prog.has_bool_dep = true;
    }
  }
  if (!prog.has_bool_dep) {
    prog.ops.clear();
  }
  return prog;
}

inline uint32_t EvaluatePredRegUsedMask(const NativePredRegCfProgram& prog,
                                        const uint32_t vs_bools[4]) noexcept {
  if (!prog.has_bool_dep || prog.has_dynamic_const || vs_bools == nullptr || prog.ops.empty()) {
    return prog.static_mask;
  }
  return pred_cf_detail::EvalCfOps(prog.ops, vs_bools);
}

inline constexpr uint32_t kPredBoneRowsMask = 0x000FFFF0u;  // groups 1..4: c50-c65 (bits 4..19)
inline constexpr uint32_t kPredShadowRowsMask = 0x0F000000u;  // group 6: c12-c15 (bits 24..27)
inline constexpr double kBoneDetMinAbs = 1e-4;
inline constexpr double kBoneDetStepRatioMin = 0.5;
inline constexpr double kBoneDetStepRatioMax = 2.0;
inline constexpr double kBoneDetExtrapRatioMin = 0.25;
inline constexpr double kBoneDetExtrapRatioMax = 3.0;
inline constexpr double kSe3SmallAngleRad = 0.02;  // ~1.15 deg: linear is exact to < 0.03%
inline constexpr double kSe3MaxBoneRotRad = 145.0 * (3.14159265358979323846 / 180.0);
inline constexpr double kSe3MaxScrewPitch = 1.5;
inline constexpr double kSe3MaxRotRelTransStep = 3.5;

enum class Se3BuildStatus : uint8_t {
  kNotRigid = 0,
  kSmallLinear = 1,
  kSe3Active = 2,
  kDiscontinuity = 3,
};

// Precomputed SE(3) rigid-body geodesic motion (row-vector convention: x_world = v * M) between
// tick N-1 and tick N. Evaluated cleanly at any sub-tick fraction t with det(R(t)) == det(R_N)
// (zero linear scale ballooning, exact circular pivot arc, and symmetric handling of 1-bone rigid
// c21-c24 draws via M = C * inv(VP) and multi-bone skinned c50-c65 draws).
struct NativeSe3Motion {
  float mn[16]{};
  float k01 = 0.0f;
  float k02 = 0.0f;
  float k12 = 0.0f;
  float theta = 0.0f;
  float u[3]{};
  float log_sigma = 0.0f;
  bool hold_at_n = false;  // For rigid c21-c24 discontinuity: hold M_n and lock to VP(t)
};

inline void MulMat4RowMajor(const double a[16], const double b[16], double out[16]) noexcept {
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      out[r * 4 + c] = a[r * 4 + 0] * b[0 * 4 + c] + a[r * 4 + 1] * b[1 * 4 + c] +
                       a[r * 4 + 2] * b[2 * 4 + c] + a[r * 4 + 3] * b[3 * 4 + c];
    }
  }
}

inline bool InvertMat4RowMajor(const float m[16], double out[16]) noexcept {
  double a[4][8]{};
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      const double v = static_cast<double>(m[r * 4 + c]);
      if (!std::isfinite(v)) {
        return false;
      }
      a[r][c] = v;
    }
    a[r][4 + r] = 1.0;
  }
  for (int i = 0; i < 4; ++i) {
    int piv = i;
    double best = std::fabs(a[i][i]);
    for (int r = i + 1; r < 4; ++r) {
      const double av = std::fabs(a[r][i]);
      if (av > best) {
        best = av;
        piv = r;
      }
    }
    if (best < 1e-12) {
      return false;
    }
    if (piv != i) {
      for (int c = 0; c < 8; ++c) {
        std::swap(a[i][c], a[piv][c]);
      }
    }
    const double d = a[i][i];
    for (int c = 0; c < 8; ++c) {
      a[i][c] /= d;
    }
    for (int r = 0; r < 4; ++r) {
      if (r == i) {
        continue;
      }
      const double f = a[r][i];
      for (int c = 0; c < 8; ++c) {
        a[r][c] -= f * a[i][c];
      }
    }
  }
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      if (!std::isfinite(a[r][4 + c])) {
        return false;
      }
      out[r * 4 + c] = a[r][4 + c];
    }
  }
  return true;
}

inline bool TryExtractSimilarityRowMajor(const double m[16],
                                         double& out_scale,
                                         double& out_det,
                                         double out_rot[9]) noexcept {
  for (int i = 0; i < 16; ++i) {
    if (!std::isfinite(m[i])) {
      return false;
    }
  }
  // Row-vector affine transform requires column 3 == [0, 0, 0, 1].
  if (std::fabs(m[3]) > 0.02 || std::fabs(m[7]) > 0.02 || std::fabs(m[11]) > 0.02 ||
      std::fabs(m[15] - 1.0) > 0.02) {
    return false;
  }
  const double r0[3] = {m[0], m[1], m[2]};
  const double r1[3] = {m[4], m[5], m[6]};
  const double r2[3] = {m[8], m[9], m[10]};
  const double d00 = r0[0] * r0[0] + r0[1] * r0[1] + r0[2] * r0[2];
  const double d11 = r1[0] * r1[0] + r1[1] * r1[1] + r1[2] * r1[2];
  const double d22 = r2[0] * r2[0] + r2[1] * r2[1] + r2[2] * r2[2];
  const double s2 = (d00 + d11 + d22) / 3.0;
  if (!(s2 >= 1e-6 && s2 <= 1e8)) {
    return false;
  }
  const double inv_s2 = 1.0 / s2;
  const double d01 = r0[0] * r1[0] + r0[1] * r1[1] + r0[2] * r1[2];
  const double d02 = r0[0] * r2[0] + r0[1] * r2[1] + r0[2] * r2[2];
  const double d12 = r1[0] * r2[0] + r1[1] * r2[1] + r1[2] * r2[2];
  if (std::fabs(d00 * inv_s2 - 1.0) > 0.05 || std::fabs(d11 * inv_s2 - 1.0) > 0.05 ||
      std::fabs(d22 * inv_s2 - 1.0) > 0.05 || std::fabs(d01 * inv_s2) > 0.05 ||
      std::fabs(d02 * inv_s2) > 0.05 || std::fabs(d12 * inv_s2) > 0.05) {
    return false;
  }
  const double det = r0[0] * (r1[1] * r2[2] - r1[2] * r2[1]) -
                     r0[1] * (r1[0] * r2[2] - r1[2] * r2[0]) +
                     r0[2] * (r1[0] * r2[1] - r1[1] * r2[0]);
  const double s = std::sqrt(s2);
  if (!(std::fabs(det) >= 0.5 * s2 * s)) {
    return false;
  }
  const double inv_s = 1.0 / s;
  out_scale = s;
  out_det = det;
  out_rot[0] = r0[0] * inv_s;
  out_rot[1] = r0[1] * inv_s;
  out_rot[2] = r0[2] * inv_s;
  out_rot[3] = r1[0] * inv_s;
  out_rot[4] = r1[1] * inv_s;
  out_rot[5] = r1[2] * inv_s;
  out_rot[6] = r2[0] * inv_s;
  out_rot[7] = r2[1] * inv_s;
  out_rot[8] = r2[2] * inv_s;
  return true;
}

inline Se3BuildStatus BuildSe3MotionRowMajor(const double mn[16],
                                             const double mp[16],
                                             NativeSe3Motion& out) noexcept {
  out = NativeSe3Motion{};
  double sn = 0.0, det_n = 0.0, rn[9]{};
  double sp = 0.0, det_p = 0.0, rp[9]{};
  const bool ok_n = TryExtractSimilarityRowMajor(mn, sn, det_n, rn);
  const bool ok_p = TryExtractSimilarityRowMajor(mp, sp, det_p, rp);
  if (!ok_n || !ok_p) {
    // One tick rigid and the other non-rigid indicates a slot/mode switch discontinuity.
    if (ok_n != ok_p) {
      return Se3BuildStatus::kDiscontinuity;
    }
    return Se3BuildStatus::kNotRigid;
  }
  if ((det_n * det_p) <= 0.0) {
    return Se3BuildStatus::kDiscontinuity;
  }
  const double sigma = sn / sp;
  if (!(sigma >= 0.5 && sigma <= 2.0)) {
    return Se3BuildStatus::kDiscontinuity;
  }

  // Relative rotation dR = R_p^T * R_n in SO(3) (even if det(R_n) == det(R_p) == -1).
  double dR[9]{};
  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 3; ++c) {
      dR[r * 3 + c] = rp[0 * 3 + r] * rn[0 * 3 + c] + rp[1 * 3 + r] * rn[1 * 3 + c] +
                      rp[2 * 3 + r] * rn[2 * 3 + c];
    }
  }
  const double tr = dR[0] + dR[4] + dR[8];
  const double cos_th = std::clamp((tr - 1.0) * 0.5, -1.0, 1.0);
  const double th = std::acos(cos_th);
  if (!std::isfinite(th) || th > kSe3MaxBoneRotRad) {
    return Se3BuildStatus::kDiscontinuity;
  }

  const double pn[3] = {mn[12], mn[13], mn[14]};
  const double pp[3] = {mp[12], mp[13], mp[14]};
  double p_rel_step = 0.0;
  for (int k = 0; k < 3; ++k) {
    const double s = std::fabs(pn[k] - pp[k]) / std::max(1.0, std::fabs(pn[k]));
    if (s > p_rel_step) {
      p_rel_step = s;
    }
  }
  if (th < kSe3SmallAngleRad) {
    if (p_rel_step > static_cast<double>(kNativeDrawStepThreshold)) {
      return Se3BuildStatus::kDiscontinuity;
    }
    return Se3BuildStatus::kSmallLinear;
  }

  const double sin_th = std::sin(th);
  if (sin_th < 1e-6) {
    return Se3BuildStatus::kDiscontinuity;
  }
  double k01 = (dR[1] - dR[3]) / (2.0 * sin_th);
  double k02 = (dR[2] - dR[6]) / (2.0 * sin_th);
  double k12 = (dR[5] - dR[7]) / (2.0 * sin_th);
  const double kn = std::sqrt(k01 * k01 + k02 * k02 + k12 * k12);
  if (!(kn > 1e-6)) {
    return Se3BuildStatus::kDiscontinuity;
  }
  k01 /= kn;
  k02 /= kn;
  k12 /= kn;

  // dd = p_n - p_p * dR (row vector).
  double dd[3]{};
  for (int c = 0; c < 3; ++c) {
    dd[c] = pn[c] - (pp[0] * dR[0 * 3 + c] + pp[1] * dR[1 * 3 + c] + pp[2] * dR[2 * 3 + c]);
  }
  // Unit rotation axis omega satisfying omega^T * K = 0 is (-k12, k02, -k01).
  const double pitch = std::fabs(-k12 * dd[0] + k02 * dd[1] - k01 * dd[2]);
  if (pitch > kSe3MaxScrewPitch || p_rel_step > kSe3MaxRotRelTransStep) {
    return Se3BuildStatus::kDiscontinuity;
  }

  // V(th * K)^-1 = I - (th/2)*K + (1 - (th/2)*cot(th/2))*K^2.
  const double K[3][3] = {
      {0.0, k01, k02},
      {-k01, 0.0, k12},
      {-k02, -k12, 0.0},
  };
  double K2[3][3]{};
  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 3; ++c) {
      K2[r][c] = K[r][0] * K[0][c] + K[r][1] * K[1][c] + K[r][2] * K[2][c];
    }
  }
  const double half_th = 0.5 * th;
  const double tan_half = std::tan(half_th);
  if (std::fabs(tan_half) < 1e-12) {
    return Se3BuildStatus::kDiscontinuity;
  }
  const double c2_inv = 1.0 - half_th / tan_half;
  double Vinv[3][3]{};
  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 3; ++c) {
      Vinv[r][c] = ((r == c) ? 1.0 : 0.0) - half_th * K[r][c] + c2_inv * K2[r][c];
    }
  }
  double u[3]{};
  for (int c = 0; c < 3; ++c) {
    u[c] = dd[0] * Vinv[0][c] + dd[1] * Vinv[1][c] + dd[2] * Vinv[2][c];
    if (!std::isfinite(u[c])) {
      return Se3BuildStatus::kDiscontinuity;
    }
  }

  for (int i = 0; i < 16; ++i) {
    out.mn[i] = static_cast<float>(mn[i]);
  }
  out.k01 = static_cast<float>(k01);
  out.k02 = static_cast<float>(k02);
  out.k12 = static_cast<float>(k12);
  out.theta = static_cast<float>(th);
  out.u[0] = static_cast<float>(u[0]);
  out.u[1] = static_cast<float>(u[1]);
  out.u[2] = static_cast<float>(u[2]);
  const double log_sig = (std::fabs(sigma - 1.0) > 1e-5) ? std::log(sigma) : 0.0;
  out.log_sigma = static_cast<float>(log_sig);
  out.hold_at_n = false;
  return Se3BuildStatus::kSe3Active;
}

inline void EvalSe3MotionRowMajor(const NativeSe3Motion& m, float t, double out_m[16]) noexcept {
  if (m.hold_at_n || t == 0.0f) {
    for (int i = 0; i < 16; ++i) {
      out_m[i] = static_cast<double>(m.mn[i]);
    }
    return;
  }
  const double td = static_cast<double>(t);
  const double a = td * static_cast<double>(m.theta);
  const double sa = std::sin(a);
  const double ca = std::cos(a);
  const double omc = 1.0 - ca;
  const double K[3][3] = {
      {0.0, static_cast<double>(m.k01), static_cast<double>(m.k02)},
      {-static_cast<double>(m.k01), 0.0, static_cast<double>(m.k12)},
      {-static_cast<double>(m.k02), -static_cast<double>(m.k12), 0.0},
  };
  double K2[3][3]{};
  double dRt[3][3]{};
  double Vt[3][3]{};
  const double c1 = (std::fabs(a) < 1e-4) ? (0.5 * a) : (omc / a);
  const double c2 = (std::fabs(a) < 1e-4) ? ((a * a) / 6.0) : ((a - sa) / a);
  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 3; ++c) {
      K2[r][c] = K[r][0] * K[0][c] + K[r][1] * K[1][c] + K[r][2] * K[2][c];
      const double eye = (r == c) ? 1.0 : 0.0;
      dRt[r][c] = eye + sa * K[r][c] + omc * K2[r][c];
      Vt[r][c] = eye + c1 * K[r][c] + c2 * K2[r][c];
    }
  }
  const double sc = (m.log_sigma == 0.0f) ? 1.0 : std::exp(td * static_cast<double>(m.log_sigma));
  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 3; ++c) {
      out_m[r * 4 + c] =
          sc * (static_cast<double>(m.mn[r * 4 + 0]) * dRt[0][c] +
                static_cast<double>(m.mn[r * 4 + 1]) * dRt[1][c] +
                static_cast<double>(m.mn[r * 4 + 2]) * dRt[2][c]);
    }
    out_m[r * 4 + 3] = 0.0;
  }
  const double tu[3] = {
      td * static_cast<double>(m.u[0]),
      td * static_cast<double>(m.u[1]),
      td * static_cast<double>(m.u[2]),
  };
  for (int c = 0; c < 3; ++c) {
    const double dt_c = tu[0] * Vt[0][c] + tu[1] * Vt[1][c] + tu[2] * Vt[2][c];
    out_m[12 + c] = static_cast<double>(m.mn[12]) * dRt[0][c] +
                    static_cast<double>(m.mn[13]) * dRt[1][c] +
                    static_cast<double>(m.mn[14]) * dRt[2][c] + dt_c;
  }
  out_m[15] = 1.0;
  for (int i = 0; i < 16; ++i) {
    if (!std::isfinite(out_m[i])) {
      for (int j = 0; j < 16; ++j) {
        out_m[j] = static_cast<double>(m.mn[j]);
      }
      return;
    }
  }
}

struct NativeDrawCap {
  rex::gpu::unlocked::DrawKey key{};
  float regs[rex::gpu::unlocked::kPredFloatCount]{};
  uint32_t used = 0u;
  // Float4 slot index inside `d3d.const_pool[draw.vs_const_offset..]` for each predicted register
  // (identity Xenos register index when uncompacted; packed index when vs_const_layout_hash != 0).
  std::array<uint16_t, rex::gpu::unlocked::kPredRegCount> pred_reg_slots{};
};

struct NativeCaptureSlot {
  uint32_t swap = UINT32_MAX;
  std::vector<NativeDrawCap> draws;
  float cam[16]{};
  bool cam_computed = false;
  bool have_cam = false;

  void Reset() noexcept {
    swap = UINT32_MAX;
    draws.clear();
    std::memset(cam, 0, sizeof(cam));
    cam_computed = false;
    have_cam = false;
  }
};

struct NativeDrawPredPlan {
  uint32_t partner = rex::gpu::unlocked::kNoPartner;
  uint32_t rows = 0u;
  bool camera_fallback = false;
  float group_damp[rex::gpu::unlocked::kPredGroupCount]{1.0f, 1.0f, 1.0f, 1.0f,
                                                        1.0f, 1.0f, 1.0f};
  // Per-group index into NativePredictedPlan::se3_motions for g=0 (rigid c21-c24) and
  // g=1..4 (skinned bones c50-c65). UINT32_MAX selects linear PredictBits fast path.
  uint32_t group_se3_idx[5]{UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX};
};

struct NativePredictedPlan {
  rex::gpu::unlocked::StandDown status = rex::gpu::unlocked::StandDown::kOff;
  float cam_n[16]{};
  float cam_p[16]{};
  double inv_cam_n[16]{};
  double inv_cam_p[16]{};
  bool has_inv_cam = false;
  float cam_damp = 1.0f;
  std::vector<NativeDrawPredPlan> draws;
  std::vector<NativeSe3Motion> se3_motions;
  uint32_t paired_count = 0u;
  uint32_t fallback_count = 0u;
  uint32_t patched_draw_count = 0u;
};

struct NativePredConstPatch {
  std::vector<uint32_t> draw_override_offset;
  std::vector<float> patched_const_pool;

  void Clear() noexcept {
    draw_override_offset.clear();
    patched_const_pool.clear();
  }
};

struct NativeStatefulRtScan {
  std::vector<uint32_t> protected_color_aliases;
  std::vector<uint32_t> protected_depth_aliases;
  std::vector<uint32_t> partial_color_aliases;
  std::vector<uint32_t> partial_depth_aliases;
  std::vector<uint32_t> protected_offscreen_rts;
  bool has_persistent_offscreen_load = false;

  static bool ContainsAddr(const std::vector<uint32_t>& list, uint32_t addr) noexcept {
    for (uint32_t v : list) {
      if (v == addr) {
        return true;
      }
    }
    return false;
  }

  bool IsColorAliasProtected(uint32_t addr) const noexcept {
    return addr != 0u && ContainsAddr(protected_color_aliases, addr);
  }
  bool IsDepthAliasProtected(uint32_t addr) const noexcept {
    return addr != 0u && ContainsAddr(protected_depth_aliases, addr);
  }
  bool IsColorAliasPartial(uint32_t addr) const noexcept {
    return addr != 0u && ContainsAddr(partial_color_aliases, addr);
  }
  bool IsDepthAliasPartial(uint32_t addr) const noexcept {
    return addr != 0u && ContainsAddr(partial_depth_aliases, addr);
  }
  bool IsOffscreenRtProtected(uint32_t addr) const noexcept {
    return addr != 0u && ContainsAddr(protected_offscreen_rts, addr);
  }

  void Clear() noexcept {
    protected_color_aliases.clear();
    protected_depth_aliases.clear();
    partial_color_aliases.clear();
    partial_depth_aliases.clear();
    protected_offscreen_rts.clear();
    has_persistent_offscreen_load = false;
  }
};

namespace unlocked_detail {

inline constexpr uint32_t kClearColorMask = 0x0Fu;

inline double Det3x3FromMat4Rows(const float* m16) noexcept {
  const double a00 = static_cast<double>(m16[0]);
  const double a01 = static_cast<double>(m16[1]);
  const double a02 = static_cast<double>(m16[2]);
  const double a10 = static_cast<double>(m16[4]);
  const double a11 = static_cast<double>(m16[5]);
  const double a12 = static_cast<double>(m16[6]);
  const double a20 = static_cast<double>(m16[8]);
  const double a21 = static_cast<double>(m16[9]);
  const double a22 = static_cast<double>(m16[10]);
  return a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) +
         a02 * (a10 * a21 - a11 * a20);
}

inline double Det3x3Extrapolated(const float* n16, const float* p16, double t) noexcept {
  const double a00 =
      static_cast<double>(n16[0]) + t * (static_cast<double>(n16[0]) - static_cast<double>(p16[0]));
  const double a01 =
      static_cast<double>(n16[1]) + t * (static_cast<double>(n16[1]) - static_cast<double>(p16[1]));
  const double a02 =
      static_cast<double>(n16[2]) + t * (static_cast<double>(n16[2]) - static_cast<double>(p16[2]));
  const double a10 =
      static_cast<double>(n16[4]) + t * (static_cast<double>(n16[4]) - static_cast<double>(p16[4]));
  const double a11 =
      static_cast<double>(n16[5]) + t * (static_cast<double>(n16[5]) - static_cast<double>(p16[5]));
  const double a12 =
      static_cast<double>(n16[6]) + t * (static_cast<double>(n16[6]) - static_cast<double>(p16[6]));
  const double a20 =
      static_cast<double>(n16[8]) + t * (static_cast<double>(n16[8]) - static_cast<double>(p16[8]));
  const double a21 =
      static_cast<double>(n16[9]) + t * (static_cast<double>(n16[9]) - static_cast<double>(p16[9]));
  const double a22 = static_cast<double>(n16[10]) +
                     t * (static_cast<double>(n16[10]) - static_cast<double>(p16[10]));
  return a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) +
         a02 * (a10 * a21 - a11 * a20);
}

inline bool IsFullDestResolve(const ResolveCmd& r) noexcept {
  if (r.has_dest_point && (r.dest_point[0] != 0 || r.dest_point[1] != 0)) {
    return false;
  }
  if (!r.has_src_rect) {
    return true;
  }
  const int64_t sw = static_cast<int64_t>(r.src_rect[2]) - static_cast<int64_t>(r.src_rect[0]);
  const int64_t sh = static_cast<int64_t>(r.src_rect[3]) - static_cast<int64_t>(r.src_rect[1]);
  if (sw <= 0 || sh <= 0) {
    return false;
  }
  return (r.dest_w == 0u || static_cast<uint64_t>(sw) >= static_cast<uint64_t>(r.dest_w)) &&
         (r.dest_h == 0u || static_cast<uint64_t>(sh) >= static_cast<uint64_t>(r.dest_h));
}

template <size_t InlineCap>
struct SmallAddrSet {
  uint32_t inline_items[InlineCap]{};
  size_t inline_count = 0u;
  std::vector<uint32_t> overflow;

  bool Contains(uint32_t addr) const noexcept {
    for (size_t i = 0u; i < inline_count; ++i) {
      if (inline_items[i] == addr) {
        return true;
      }
    }
    return NativeStatefulRtScan::ContainsAddr(overflow, addr);
  }

  void Insert(uint32_t addr) {
    if (addr == 0u || Contains(addr)) {
      return;
    }
    if (inline_count < InlineCap) {
      inline_items[inline_count++] = addr;
    } else {
      overflow.push_back(addr);
    }
  }
};

}  // namespace unlocked_detail

// Verifies that linear component-wise extrapolation of a 3x3 bone transform (c50-c65) neither
// flips handedness nor explodes/collapses volume (e.g. 90-180 deg wall-kick facing snaps or
// bone-slot swaps that pass DrawStep <= 2.0 yet scale/twist skinned vertices into a vortex).
// Degenerate/non-matrix registers (|det(N)| <= kBoneDetMinAbs) are left untouched.
inline bool IsBoneMatrixExtrapolationSafe(const float* n16,
                                          const float* p16,
                                          double group_damp = 1.0) noexcept {
  if (n16 == nullptr || p16 == nullptr) {
    return false;
  }
  const double det_n = unlocked_detail::Det3x3FromMat4Rows(n16);
  if (!std::isfinite(det_n) || std::fabs(det_n) <= kBoneDetMinAbs) {
    return true;
  }
  const double det_p = unlocked_detail::Det3x3FromMat4Rows(p16);
  if (!std::isfinite(det_p) || std::fabs(det_p) <= kBoneDetMinAbs) {
    return false;
  }
  const double step_ratio = det_n / det_p;
  if (!(step_ratio >= kBoneDetStepRatioMin && step_ratio <= kBoneDetStepRatioMax)) {
    return false;
  }
  const double d = std::isfinite(group_damp) ? std::clamp(group_damp, 0.0, 1.0) : 1.0;
  for (double base_t : {0.5, 0.75}) {
    const double det_ext = unlocked_detail::Det3x3Extrapolated(n16, p16, base_t * d);
    if (!std::isfinite(det_ext)) {
      return false;
    }
    const double ratio = det_ext / det_n;
    if (!(ratio >= kBoneDetExtrapRatioMin && ratio <= kBoneDetExtrapRatioMax)) {
      return false;
    }
  }
  return true;
}

// Builds a pairing DrawKey that isolates distinct mesh slices (ib_cache_key), render passes
// (guest RT dimensions + rasterizer culling/winding), and primary albedo/RT binding
// (ps_textures[0]) so symmetric fighter limbs, mirror-match P1/P2 submeshes, and water-reflection
// vs. main-pass draws never cross-pair on draw-order swaps. Intentionally excludes
// vf_slots[0].phys_addr (DOA4 double-buffers dynamic skinned VBs) and `used` (shadow/partial
// register bit changes still pair via `cur.used & prev.used`).
inline rex::gpu::unlocked::DrawKey BuildNativeDrawPairKey(const Draw3DCmd& draw,
                                                          uint64_t vs_key,
                                                          uint64_t ps_key) noexcept {
  auto mix64 = [](uint64_t h, uint64_t v) noexcept -> uint64_t {
    h ^= v + 0x9E3779B97F4A7C15ull + (h << 6u) + (h >> 2u);
    h ^= h >> 30u;
    h *= 0xBF58476D1CE4E5B9ull;
    h ^= h >> 27u;
    h *= 0x94D049BB133111EBull;
    h ^= h >> 31u;
    return h;
  };
  const uint64_t ib_key = draw.is_indexed ? draw.ib_cache_key : 0u;
  const uint64_t rt_dims =
      (static_cast<uint64_t>(draw.guest_rt_w) << 32u) | static_cast<uint64_t>(draw.guest_rt_h);
  const uint64_t raster_bits =
      static_cast<uint64_t>(draw.raster_key.cull_mode & 3u) |
      ((draw.raster_key.front_face_cw ? 1ull : 0ull) << 2u);
  uint64_t key_vs = mix64(vs_key, ib_key);
  key_vs = mix64(key_vs, rt_dims);
  key_vs = mix64(key_vs, raster_bits);

  uint64_t key_ps = mix64(ps_key, draw.ps_textures[0].tex_key);
  if (draw.ps_textures[0].rt_alias != 0u) {
    key_ps = mix64(key_ps, draw.ps_textures[0].rt_alias);
  }
  return rex::gpu::unlocked::DrawKey{
      key_vs,
      key_ps,
      static_cast<uint32_t>(draw.topology),
      draw.is_indexed ? draw.index_count : draw.vertex_count,
  };
}

// Extracts compact predicted VS constant snapshots for every 3D draw in `d3d`.
// `lookup_meta(draw, out_vs_key, out_ps_key, out_used_mask)` resolves shader IDs and the 28-bit
// register mask without allocating or compiling.
template <typename MetaLookupFn>
inline void BuildNativeCaptureSlot(uint32_t swap,
                                   const Native3DFrameData& d3d,
                                   MetaLookupFn&& lookup_meta,
                                   NativeCaptureSlot& out) {
  out.Reset();
  out.swap = swap;
  out.draws.resize(d3d.draws_3d.size());
  const size_t pool_size = d3d.const_pool.size();
  for (size_t i = 0u; i < d3d.draws_3d.size(); ++i) {
    const Draw3DCmd& draw = d3d.draws_3d[i];
    NativeDrawCap& cap = out.draws[i];
    uint64_t vs_key = static_cast<uint64_t>(draw.vs_handle);
    uint64_t ps_key = static_cast<uint64_t>(draw.ps_handle);
    uint32_t used_mask = 0u;
    std::array<uint16_t, rex::gpu::unlocked::kPredRegCount> reg_slots{};
    for (uint32_t r = 0u; r < rex::gpu::unlocked::kPredRegCount; ++r) {
      reg_slots[r] = static_cast<uint16_t>(kPredXenosRegIndices[r]);
    }
    if constexpr (std::is_invocable_v<MetaLookupFn, const Draw3DCmd&, uint64_t&, uint64_t&,
                                      uint32_t&,
                                      std::array<uint16_t, rex::gpu::unlocked::kPredRegCount>&>) {
      lookup_meta(draw, vs_key, ps_key, used_mask, reg_slots);
    } else {
      lookup_meta(draw, vs_key, ps_key, used_mask);
      if (draw.vs_const_layout_hash != 0u) {
        used_mask = 0u;
      }
    }
    cap.key = BuildNativeDrawPairKey(draw, vs_key, ps_key);
    cap.pred_reg_slots = reg_slots;

    const uint32_t avail_floats =
        (draw.vs_const_offset < pool_size)
            ? static_cast<uint32_t>(
                  std::min<size_t>(draw.vs_const_count, pool_size - draw.vs_const_offset))
            : 0u;
    const float* src = (avail_floats > 0u) ? (d3d.const_pool.data() + draw.vs_const_offset) : nullptr;
    uint32_t effective_used = 0u;
    for (uint32_t r = 0u; r < rex::gpu::unlocked::kPredRegCount; ++r) {
      const uint16_t slot = reg_slots[r];
      const uint32_t reg_float_off =
          (slot != kInvalidPredRegSlot) ? (static_cast<uint32_t>(slot) * 4u) : UINT32_MAX;
      if (src != nullptr && (used_mask & (1u << r)) != 0u && slot != kInvalidPredRegSlot &&
          reg_float_off + 4u <= avail_floats) {
        std::memcpy(&cap.regs[r * 4u], src + reg_float_off, 4u * sizeof(float));
        effective_used |= (1u << r);
      } else {
        cap.regs[r * 4u + 0u] = 0.0f;
        cap.regs[r * 4u + 1u] = 0.0f;
        cap.regs[r * 4u + 2u] = 0.0f;
        cap.regs[r * 4u + 3u] = 0.0f;
      }
    }
    cap.used = effective_used;
  }
}

// Pairs tick N (`cur`) with tick N-1 (`prev`), detects camera cuts and per-draw jumps, computes
// per-group reversal damping when `prev2` is available, and identifies camera-fallback rows for
// unpaired draws carrying the tick's global camera VP. Reuses all caller-owned scratch/vectors.
inline void BuildNativePredictedPlan(
    NativeCaptureSlot& cur,
    NativeCaptureSlot& prev,
    const NativeCaptureSlot* prev2,
    std::span<const uint32_t> prev_partners,
    double damp,
    rex::gpu::unlocked::PairScratch& pair_scratch,
    rex::gpu::unlocked::CameraScratch& cam_scratch,
    std::vector<rex::gpu::unlocked::DrawConsts>& view_cur,
    std::vector<rex::gpu::unlocked::DrawConsts>& view_prev,
    std::vector<uint32_t>& cur_partners_out,
    NativePredictedPlan& out_plan) {
  out_plan.status = rex::gpu::unlocked::StandDown::kOff;
  std::memset(out_plan.cam_n, 0, sizeof(out_plan.cam_n));
  std::memset(out_plan.cam_p, 0, sizeof(out_plan.cam_p));
  std::memset(out_plan.inv_cam_n, 0, sizeof(out_plan.inv_cam_n));
  std::memset(out_plan.inv_cam_p, 0, sizeof(out_plan.inv_cam_p));
  out_plan.has_inv_cam = false;
  out_plan.cam_damp = 1.0f;
  out_plan.draws.clear();
  out_plan.se3_motions.clear();
  out_plan.paired_count = 0u;
  out_plan.fallback_count = 0u;
  out_plan.patched_draw_count = 0u;

  if (prev.swap == UINT32_MAX) {
    cur_partners_out.clear();
    out_plan.status = rex::gpu::unlocked::StandDown::kNoPrevTick;
    return;
  }

  view_cur.resize(cur.draws.size());
  for (size_t i = 0u; i < cur.draws.size(); ++i) {
    view_cur[i] =
        rex::gpu::unlocked::DrawConsts{cur.draws[i].key, cur.draws[i].regs, cur.draws[i].used};
  }
  view_prev.resize(prev.draws.size());
  for (size_t i = 0u; i < prev.draws.size(); ++i) {
    view_prev[i] =
        rex::gpu::unlocked::DrawConsts{prev.draws[i].key, prev.draws[i].regs, prev.draws[i].used};
  }

  if (!cur.cam_computed) {
    cur.have_cam = rex::gpu::unlocked::SelectCamera(view_cur, cur.cam, cam_scratch);
    cur.cam_computed = true;
  }
  if (!prev.cam_computed) {
    prev.have_cam = rex::gpu::unlocked::SelectCamera(view_prev, prev.cam, cam_scratch);
    prev.cam_computed = true;
  }
  if (!cur.have_cam || !prev.have_cam) {
    cur_partners_out.clear();
    out_plan.status = rex::gpu::unlocked::StandDown::kNoCamera;
    return;
  }

  const float cam_step = rex::gpu::unlocked::CameraStep(cur.cam, prev.cam);
  if (rex::gpu::unlocked::IsCut(cam_step, kNativeCameraCutThreshold)) {
    cur_partners_out.clear();
    out_plan.status = rex::gpu::unlocked::StandDown::kCut;
    return;
  }

  std::memcpy(out_plan.cam_n, cur.cam, sizeof(out_plan.cam_n));
  std::memcpy(out_plan.cam_p, prev.cam, sizeof(out_plan.cam_p));
  out_plan.has_inv_cam =
      InvertMat4RowMajor(out_plan.cam_n, out_plan.inv_cam_n) &&
      InvertMat4RowMajor(out_plan.cam_p, out_plan.inv_cam_p);
  const bool have_prev2 = (prev2 != nullptr && prev2->swap != UINT32_MAX);
  if (have_prev2 && prev2->have_cam) {
    out_plan.cam_damp =
        static_cast<float>(rex::gpu::unlocked::DampFor(cur.cam, prev.cam, prev2->cam, 16u, damp));
  }

  rex::gpu::unlocked::PairByConstants(view_cur, view_prev, cur_partners_out, pair_scratch);

  static constexpr uint32_t kIdentityPacked[rex::gpu::unlocked::kPredRegCount] = {
      0u,  1u,  2u,  3u,  4u,  5u,  6u,  7u,  8u,  9u,  10u, 11u, 12u, 13u,
      14u, 15u, 16u, 17u, 18u, 19u, 20u, 21u, 22u, 23u, 24u, 25u, 26u, 27u,
  };

  auto group_draw_step = [](const NativeDrawCap& nc, const NativeDrawCap& pc, uint32_t mask) noexcept {
    float step = 0.0f;
    for (uint32_t r = 0u; r < rex::gpu::unlocked::kPredRegCount; ++r) {
      if ((mask & (1u << r)) == 0u) {
        continue;
      }
      for (uint32_t k = 0u; k < 4u; ++k) {
        const float a = nc.regs[r * 4u + k];
        const float b = pc.regs[r * 4u + k];
        if (!std::isfinite(a) || !std::isfinite(b)) {
          return std::numeric_limits<float>::infinity();
        }
        const float s = std::fabs(a - b) / std::max(1.0f, std::fabs(a));
        if (s > step) {
          step = s;
        }
      }
    }
    return step;
  };

  double cam_n_d[16]{};
  if (out_plan.has_inv_cam) {
    for (int k = 0; k < 16; ++k) {
      cam_n_d[k] = static_cast<double>(out_plan.cam_n[k]);
    }
  }

  out_plan.draws.resize(cur.draws.size());
  for (size_t i = 0u; i < cur.draws.size(); ++i) {
    NativeDrawPredPlan dp{};
    const uint32_t partner =
        (i < cur_partners_out.size()) ? cur_partners_out[i] : rex::gpu::unlocked::kNoPartner;
    if (partner != rex::gpu::unlocked::kNoPartner && partner < prev.draws.size()) {
      dp.partner = partner;
      const uint32_t both = cur.draws[i].used & prev.draws[partner].used;
      if (both != 0u) {
        const NativeDrawCap& nc = cur.draws[i];
        const NativeDrawCap& pc = prev.draws[partner];

        // Camera VP group 5 (c29-c32) step check: a large jump on the draw's own camera rejects
        // the whole draw. Shadow MVP group 6 (c12-c15) is guarded independently so shadow frustum
        // shifts never freeze fighter limbs.
        const uint32_t cam29_rows = both & (0xFu << 20u);
        bool draw_rejected =
            (cam29_rows != 0u && group_draw_step(nc, pc, cam29_rows) > kNativeDrawStepThreshold);

        uint32_t active_rows = both;
        const uint32_t shadow_rows = both & kPredShadowRowsMask;
        if (shadow_rows != 0u &&
            group_draw_step(nc, pc, shadow_rows) > kNativeDrawStepThreshold) {
          active_rows &= ~kPredShadowRowsMask;
        }

        const size_t saved_se3_size = out_plan.se3_motions.size();
        bool rigid_c21_handled = false;
        bool any_bone_discontinuity = false;
        bool pure_trans_bone_teleport = false;

        if (!draw_rejected) {
          // Group 0 (c21-c24): recover 1-bone rigid world transform M = C * inv(VP) so 1-bone
          // character armor pieces (e.g. boots/helmets) extrapolate via the exact same SE(3)
          // geodesic and discontinuity rules as multi-bone skinned meshes (c50-c65).
          const uint32_t g0_rows = active_rows & 0xFu;
          if (g0_rows == 0xFu) {
            const bool is_main_cam =
                (std::memcmp(nc.regs, out_plan.cam_n, 16u * sizeof(float)) == 0 &&
                 std::memcmp(pc.regs, out_plan.cam_p, 16u * sizeof(float)) == 0);
            if (!is_main_cam && out_plan.has_inv_cam) {
              double cn_d[16]{}, cp_d[16]{}, mn[16]{}, mp[16]{}, check_c[16]{};
              for (int k = 0; k < 16; ++k) {
                cn_d[k] = static_cast<double>(nc.regs[k]);
                cp_d[k] = static_cast<double>(pc.regs[k]);
              }
              MulMat4RowMajor(cn_d, out_plan.inv_cam_n, mn);
              MulMat4RowMajor(cp_d, out_plan.inv_cam_p, mp);
              MulMat4RowMajor(mn, cam_n_d, check_c);
              bool roundtrip_ok = true;
              for (int k = 0; k < 16; ++k) {
                const double tol = 1e-3 * std::max(1.0, std::fabs(cn_d[k]));
                if (!std::isfinite(check_c[k]) || std::fabs(check_c[k] - cn_d[k]) > tol) {
                  roundtrip_ok = false;
                  break;
                }
              }
              if (roundtrip_ok) {
                NativeSe3Motion mot{};
                const Se3BuildStatus st = BuildSe3MotionRowMajor(mn, mp, mot);
                if (st == Se3BuildStatus::kSe3Active) {
                  dp.group_se3_idx[0] = static_cast<uint32_t>(out_plan.se3_motions.size());
                  out_plan.se3_motions.push_back(mot);
                  rigid_c21_handled = true;
                } else if (st == Se3BuildStatus::kSmallLinear) {
                  rigid_c21_handled = true;
                } else if (st == Se3BuildStatus::kDiscontinuity) {
                  // Hold 1-bone rigid part at tick N while multiplying by VP(t) so it stays locked
                  // to the moving camera without vortexing or detaching from held skinned limbs.
                  double sn_tmp = 0.0, det_tmp = 0.0, rn_tmp[9]{};
                  if (TryExtractSimilarityRowMajor(mn, sn_tmp, det_tmp, rn_tmp)) {
                    NativeSe3Motion hold_mot{};
                    for (int k = 0; k < 16; ++k) {
                      hold_mot.mn[k] = static_cast<float>(mn[k]);
                    }
                    hold_mot.hold_at_n = true;
                    dp.group_se3_idx[0] = static_cast<uint32_t>(out_plan.se3_motions.size());
                    out_plan.se3_motions.push_back(hold_mot);
                    rigid_c21_handled = true;
                  } else {
                    draw_rejected = true;
                  }
                }
              }
            }
            if (!draw_rejected && !rigid_c21_handled &&
                group_draw_step(nc, pc, g0_rows) > kNativeDrawStepThreshold) {
              draw_rejected = true;
            }
          } else if (g0_rows != 0u &&
                     group_draw_step(nc, pc, g0_rows) > kNativeDrawStepThreshold) {
            draw_rejected = true;
          }
        }

        // Compute per-group reversal damping before evaluating non-rigid bone guards.
        if (!draw_rejected && have_prev2 && partner < prev_partners.size()) {
          const uint32_t pp = prev_partners[partner];
          if (pp != rex::gpu::unlocked::kNoPartner && pp < prev2->draws.size()) {
            for (uint32_t g = 0u; g < rex::gpu::unlocked::kPredGroupCount; ++g) {
              const uint32_t gbase = g * 4u;
              const uint32_t gmask = 0xFu << gbase;
              const uint32_t group_rows = active_rows & gmask;
              if (group_rows == 0u || (prev2->draws[pp].used & group_rows) != group_rows) {
                continue;
              }
              if (group_rows == gmask) {
                dp.group_damp[g] = static_cast<float>(rex::gpu::unlocked::DampFor(
                    nc.regs + g * 16u, pc.regs + g * 16u, prev2->draws[pp].regs + g * 16u, 16u,
                    damp));
              } else {
                float n_buf[16]{};
                float p_buf[16]{};
                float pp_buf[16]{};
                size_t packed = 0u;
                for (uint32_t r = 0u; r < 4u; ++r) {
                  if ((group_rows & (1u << (gbase + r))) == 0u) {
                    continue;
                  }
                  const size_t src_off = static_cast<size_t>(gbase + r) * 4u;
                  std::memcpy(n_buf + packed, &nc.regs[src_off], 4u * sizeof(float));
                  std::memcpy(p_buf + packed, &pc.regs[src_off], 4u * sizeof(float));
                  std::memcpy(pp_buf + packed, &prev2->draws[pp].regs[src_off], 4u * sizeof(float));
                  packed += 4u;
                }
                dp.group_damp[g] = static_cast<float>(
                    rex::gpu::unlocked::DampFor(n_buf, p_buf, pp_buf, packed, damp));
              }
            }
          }
        }

        // Groups 1..4 (c50-c65): SE(3) rigid-body geodesic extrapolation for skinned bones.
        // Fast kicks (e.g. 75-120 deg/tick) preserve det == 1.000 along their true pivot arc
        // instead of ballooning or tripping a low linear-det cutoff and detaching from rigid limbs.
        if (!draw_rejected) {
          const size_t bone_se3_base = out_plan.se3_motions.size();
          for (uint32_t g = 1u; g <= 4u; ++g) {
            const uint32_t gmask = 0xFu << (g * 4u);
            const uint32_t group_rows = active_rows & gmask;
            if (group_rows == 0u) {
              continue;
            }
            if (group_rows == gmask) {
              double mn[16]{}, mp[16]{};
              for (int k = 0; k < 16; ++k) {
                mn[k] = static_cast<double>(nc.regs[g * 16u + k]);
                mp[k] = static_cast<double>(pc.regs[g * 16u + k]);
              }
              NativeSe3Motion mot{};
              const Se3BuildStatus st = BuildSe3MotionRowMajor(mn, mp, mot);
              if (st == Se3BuildStatus::kSe3Active) {
                dp.group_se3_idx[g] = static_cast<uint32_t>(out_plan.se3_motions.size());
                out_plan.se3_motions.push_back(mot);
              } else if (st == Se3BuildStatus::kSmallLinear) {
                // Fast linear path (rotation < 1.15 deg, translation step <= 2.0).
              } else if (st == Se3BuildStatus::kDiscontinuity) {
                any_bone_discontinuity = true;
                // A pure-translation bone teleport without camera c29-c32 (e.g. cross-paired or
                // teleported prop draw) rejects the whole draw matching Xenos DrawStep > 2.0.
                if (cam29_rows == 0u &&
                    group_draw_step(nc, pc, group_rows) > kNativeDrawStepThreshold) {
                  pure_trans_bone_teleport = true;
                }
                break;
              } else {
                // Non-rigid matrix in c50-c65: keep DrawStep + linear det safety check.
                if (group_draw_step(nc, pc, group_rows) > kNativeDrawStepThreshold) {
                  if (cam29_rows == 0u) {
                    pure_trans_bone_teleport = true;
                  }
                  any_bone_discontinuity = true;
                  break;
                }
                if (!IsBoneMatrixExtrapolationSafe(nc.regs + g * 16u, pc.regs + g * 16u,
                                                   static_cast<double>(dp.group_damp[g]))) {
                  any_bone_discontinuity = true;
                  break;
                }
              }
            } else {
              // Partial bone register mask (e.g. 3 rows or single vec4 in synthetic/custom shader).
              if (group_draw_step(nc, pc, group_rows) > kNativeDrawStepThreshold) {
                draw_rejected = true;
                break;
              }
              const uint32_t rot_mask = 0x7u << (g * 4u);
              if ((group_rows & rot_mask) == rot_mask &&
                  !IsBoneMatrixExtrapolationSafe(nc.regs + g * 16u, pc.regs + g * 16u,
                                                 static_cast<double>(dp.group_damp[g]))) {
                any_bone_discontinuity = true;
                break;
              }
            }
          }
          if (pure_trans_bone_teleport) {
            draw_rejected = true;
          } else if (any_bone_discontinuity) {
            active_rows &= ~kPredBoneRowsMask;
            for (uint32_t g = 1u; g <= 4u; ++g) {
              dp.group_se3_idx[g] = UINT32_MAX;
            }
            out_plan.se3_motions.resize(bone_se3_base);
          }
        }

        if (draw_rejected) {
          out_plan.se3_motions.resize(saved_se3_size);
          for (uint32_t g = 0u; g < 5u; ++g) {
            dp.group_se3_idx[g] = UINT32_MAX;
          }
        } else if (active_rows != 0u) {
          dp.rows = active_rows;
          ++out_plan.paired_count;
        }
      }
    } else {
      const uint32_t fb_rows = rex::gpu::unlocked::CameraFallbackRows(
          cur.draws[i].regs, cur.draws[i].used, kIdentityPacked, out_plan.cam_n);
      if (fb_rows != 0u) {
        dp.rows = fb_rows;
        dp.camera_fallback = true;
        dp.group_damp[0] = out_plan.cam_damp;
        dp.group_damp[5] = out_plan.cam_damp;
        ++out_plan.fallback_count;
      }
    }
    if (dp.rows != 0u) {
      ++out_plan.patched_draw_count;
    }
    out_plan.draws[i] = dp;
  }

  out_plan.status = rex::gpu::unlocked::StandDown::kNone;
}

// Writes independent per-draw extrapolated VS constant slices into `out_patch` without mutating
// `d3d.const_pool`. Draws sharing the same `vs_const_offset` receive separate override slices (or
// UINT32_MAX when unpatched).
inline void PatchDrawConstantsForFraction(float t,
                                          const Native3DFrameData& d3d,
                                          const NativeCaptureSlot& cur,
                                          const NativeCaptureSlot& prev,
                                          const NativePredictedPlan& plan,
                                          NativePredConstPatch& out_patch) {
  out_patch.Clear();
  const size_t draw_count = d3d.draws_3d.size();
  out_patch.draw_override_offset.assign(draw_count, UINT32_MAX);
  if (plan.status != rex::gpu::unlocked::StandDown::kNone || !(t > 0.0f)) {
    return;
  }

  const size_t pool_size = d3d.const_pool.size();
  constexpr size_t kMaxOverrideOffset = 0x80000000u;

  double vp_t[16]{};
  if (plan.has_inv_cam) {
    const double t_cam = static_cast<double>(t) * static_cast<double>(plan.cam_damp);
    for (int k = 0; k < 16; ++k) {
      const double n = static_cast<double>(plan.cam_n[k]);
      const double p = static_cast<double>(plan.cam_p[k]);
      vp_t[k] = (std::isfinite(n) && std::isfinite(p)) ? (n + t_cam * (n - p)) : n;
    }
  }

  for (size_t i = 0u; i < draw_count && i < cur.draws.size() && i < plan.draws.size(); ++i) {
    const NativeDrawPredPlan& dp = plan.draws[i];
    if (dp.rows == 0u) {
      continue;
    }
    const Draw3DCmd& draw = d3d.draws_3d[i];
    if (draw.vs_const_count == 0u || draw.vs_const_offset >= pool_size) {
      continue;
    }
    if (!dp.camera_fallback &&
        (dp.partner == rex::gpu::unlocked::kNoPartner || dp.partner >= prev.draws.size())) {
      continue;
    }
    if (out_patch.patched_const_pool.size() >= kMaxOverrideOffset ||
        draw.vs_const_count > kMaxOverrideOffset - out_patch.patched_const_pool.size()) {
      continue;
    }

    const uint32_t avail_floats =
        static_cast<uint32_t>(std::min<size_t>(draw.vs_const_count, pool_size - draw.vs_const_offset));
    const uint32_t override_off = static_cast<uint32_t>(out_patch.patched_const_pool.size());
    out_patch.patched_const_pool.resize(out_patch.patched_const_pool.size() + draw.vs_const_count,
                                        0.0f);
    float* dst = out_patch.patched_const_pool.data() + override_off;
    std::memcpy(dst, d3d.const_pool.data() + draw.vs_const_offset,
                static_cast<size_t>(avail_floats) * sizeof(float));

    bool any_patched = false;
    const NativeDrawCap& cur_cap = cur.draws[i];
    auto resolve_pred_float_off = [&](uint32_t r) noexcept -> uint32_t {
      const uint16_t slot = (draw.vs_const_layout_hash != 0u)
                                ? cur_cap.pred_reg_slots[r]
                                : static_cast<uint16_t>(kPredXenosRegIndices[r]);
      return (slot != kInvalidPredRegSlot) ? (static_cast<uint32_t>(slot) * 4u) : UINT32_MAX;
    };
    if (dp.camera_fallback) {
      uint32_t pred_bits[rex::gpu::unlocked::kPredFloatCount]{};
      rex::gpu::unlocked::PredictCameraFallbackRows(plan.cam_n, plan.cam_p, dp.rows,
                                                    t * plan.cam_damp, pred_bits);
      for (uint32_t r = 0u; r < rex::gpu::unlocked::kPredRegCount; ++r) {
        if ((dp.rows & (1u << r)) == 0u) {
          continue;
        }
        const uint32_t reg_float_off = resolve_pred_float_off(r);
        if (reg_float_off == UINT32_MAX || reg_float_off + 4u > avail_floats) {
          continue;
        }
        std::memcpy(dst + reg_float_off, &pred_bits[r * 4u], 4u * sizeof(uint32_t));
        any_patched = true;
      }
    } else {
      const NativeDrawCap& nc = cur_cap;
      const NativeDrawCap& pc = prev.draws[dp.partner];
      for (uint32_t g = 0u; g < rex::gpu::unlocked::kPredGroupCount; ++g) {
        const uint32_t gbase = g * 4u;
        const uint32_t gmask = 0xFu << gbase;
        const uint32_t group_rows = dp.rows & gmask;
        if (group_rows == 0u) {
          continue;
        }
        const float tr = t * dp.group_damp[g];
        if (g < 5u && dp.group_se3_idx[g] != UINT32_MAX &&
            dp.group_se3_idx[g] < plan.se3_motions.size() && group_rows == gmask) {
          double m_ext[16]{};
          EvalSe3MotionRowMajor(plan.se3_motions[dp.group_se3_idx[g]], tr, m_ext);
          double final_m[16]{};
          if (g == 0u && plan.has_inv_cam) {
            MulMat4RowMajor(m_ext, vp_t, final_m);
          } else {
            std::memcpy(final_m, m_ext, sizeof(final_m));
          }
          for (uint32_t r_off = 0u; r_off < 4u; ++r_off) {
            const uint32_t reg_float_off = resolve_pred_float_off(gbase + r_off);
            if (reg_float_off == UINT32_MAX || reg_float_off + 4u > avail_floats) {
              continue;
            }
            for (uint32_t k = 0u; k < 4u; ++k) {
              const float vf = static_cast<float>(final_m[r_off * 4u + k]);
              dst[reg_float_off + k] =
                  std::isfinite(vf) ? vf : nc.regs[(gbase + r_off) * 4u + k];
            }
            any_patched = true;
          }
          continue;
        }
        for (uint32_t r_off = 0u; r_off < 4u; ++r_off) {
          const uint32_t r = gbase + r_off;
          if ((group_rows & (1u << r)) == 0u) {
            continue;
          }
          const uint32_t reg_float_off = resolve_pred_float_off(r);
          if (reg_float_off == UINT32_MAX || reg_float_off + 4u > avail_floats) {
            continue;
          }
          for (uint32_t k = 0u; k < 4u; ++k) {
            uint32_t n_bits = 0u;
            uint32_t p_bits = 0u;
            std::memcpy(&n_bits, &nc.regs[r * 4u + k], sizeof(uint32_t));
            std::memcpy(&p_bits, &pc.regs[r * 4u + k], sizeof(uint32_t));
            const uint32_t pred = rex::gpu::unlocked::PredictBits(n_bits, p_bits, tr);
            std::memcpy(&dst[reg_float_off + k], &pred, sizeof(uint32_t));
          }
          any_patched = true;
        }
      }
    }

    if (any_patched) {
      out_patch.draw_override_offset[i] = override_off;
    } else {
      out_patch.patched_const_pool.resize(override_off);
    }
  }
}

// Scans a frame's command list to flag color/depth RT aliases that are read before a full-dest
// resolve or written by a partial resolve (so predicted passes redirect writes to scratch targets),
// and detects draws to an offscreen color RT before any full color clear on that RT in this frame.
inline void AnalyzeFrameStatefulRts(const NativeFrameBundle& bundle, NativeStatefulRtScan& out) {
  out.Clear();
  unlocked_detail::SmallAddrSet<64u> full_resolved_color;
  unlocked_detail::SmallAddrSet<32u> full_resolved_depth;
  unlocked_detail::SmallAddrSet<32u> cleared_offscreen_rts;
  uint32_t active_rt_key = 0u;

  auto push_unique = [](std::vector<uint32_t>& vec, uint32_t addr) {
    if (addr != 0u && !NativeStatefulRtScan::ContainsAddr(vec, addr)) {
      vec.push_back(addr);
    }
  };
  auto note_sample = [&](uint32_t addr, bool is_depth) {
    if (addr == 0u) {
      return;
    }
    if (is_depth) {
      if (!full_resolved_depth.Contains(addr)) {
        push_unique(out.protected_depth_aliases, addr);
      }
    } else {
      if (!full_resolved_color.Contains(addr)) {
        push_unique(out.protected_color_aliases, addr);
      }
    }
  };
  auto note_offscreen_write = [&]() {
    if (active_rt_key != 0u && !cleared_offscreen_rts.Contains(active_rt_key)) {
      push_unique(out.protected_offscreen_rts, active_rt_key);
      out.has_persistent_offscreen_load = true;
    }
  };

  const NativeFrameCommands& cmds = bundle.cmds;
  const Native3DFrameData& d3d = bundle.d3d;
  for (const NativeCmdEntry& entry : cmds.order) {
    switch (entry.type) {
      case NativeCmdType::kSetRt: {
        if (entry.index >= cmds.set_rts.size()) {
          break;
        }
        const SetRenderTargetCmd& rt = cmds.set_rts[entry.index];
        active_rt_key = (!rt.has_color_target || rt.is_main_rt) ? 0u : rt.rt_guest_addr;
        break;
      }
      case NativeCmdType::kClear: {
        if (entry.index >= cmds.clears.size()) {
          break;
        }
        const ClearCmd& clr = cmds.clears[entry.index];
        if (active_rt_key != 0u && (clr.flags & unlocked_detail::kClearColorMask) != 0u) {
          if (!clr.has_rect) {
            cleared_offscreen_rts.Insert(active_rt_key);
          } else {
            note_offscreen_write();
          }
        }
        break;
      }
      case NativeCmdType::kResolve: {
        if (entry.index >= cmds.resolves.size()) {
          break;
        }
        const ResolveCmd& r = cmds.resolves[entry.index];
        if (r.dest_tex_addr != 0u) {
          if (unlocked_detail::IsFullDestResolve(r)) {
            if (r.is_depth) {
              full_resolved_depth.Insert(r.dest_tex_addr);
            } else {
              full_resolved_color.Insert(r.dest_tex_addr);
            }
          } else {
            if (r.is_depth) {
              push_unique(out.partial_depth_aliases, r.dest_tex_addr);
              push_unique(out.protected_depth_aliases, r.dest_tex_addr);
            } else {
              push_unique(out.partial_color_aliases, r.dest_tex_addr);
              push_unique(out.protected_color_aliases, r.dest_tex_addr);
            }
          }
        }
        if (active_rt_key != 0u && (r.clear_flags & unlocked_detail::kClearColorMask) != 0u) {
          // If this offscreen color RT was not cleared earlier in the frame, resolving with
          // color clear_flags clears/overwrites previous-frame content; protect it before
          // marking it cleared for subsequent draws.
          note_offscreen_write();
          cleared_offscreen_rts.Insert(active_rt_key);
        }
        break;
      }
      case NativeCmdType::kDraw2D: {
        if (entry.index >= cmds.draws.size()) {
          break;
        }
        const Draw2DCmd& d = cmds.draws[entry.index];
        if (d.blend_key.write_mask != 0u) {
          note_offscreen_write();
        }
        for (uint32_t slot = 0u; slot < 3u; ++slot) {
          note_sample(d.tex_rt_aliases[slot], false);
        }
        break;
      }
      case NativeCmdType::kDraw3D: {
        if (entry.index >= d3d.draws_3d.size()) {
          break;
        }
        const Draw3DCmd& d = d3d.draws_3d[entry.index];
        if (d.raster_key.cull_mode == 3u) {
          break;
        }
        if (d.ps_handle != 0u && d.blend_key.write_mask != 0u) {
          note_offscreen_write();
        }
        for (uint32_t slot = 0u; slot < 16u; ++slot) {
          if (d.ps_textures[slot].rt_alias != 0u) {
            note_sample(d.ps_textures[slot].rt_alias, d.ps_textures[slot].is_depth_alias);
          }
        }
        for (uint32_t slot = 0u; slot < 4u; ++slot) {
          if (d.vs_textures[slot].rt_alias != 0u) {
            note_sample(d.vs_textures[slot].rt_alias, d.vs_textures[slot].is_depth_alias);
          }
        }
        break;
      }
      case NativeCmdType::kSetDs:
      case NativeCmdType::kEvict:
        break;
    }
  }
}

inline constexpr double kNextTickGuardMs = 2.0;
inline constexpr int64_t kNextTickGuardNs = 2000000LL;
inline constexpr int64_t kSlotGpuGuardNs = 500000LL;
inline constexpr int64_t kTickDurationNs = 16666667LL;

struct NativeBudgetConfig {
  double tick_ms = 1000.0 / 60.0;
  double margin_one_ms = 0.8;
  double margin_multi_ms = 1.8;
  double next_tick_guard_ms = kNextTickGuardMs;
  double rise_alpha = 0.35;
  double fall_alpha = 0.10;
  double skip_decay = 0.99;
  double acquire_stall_threshold_ms = 2.0;
  uint32_t stall_cooldown_ticks = 4u;
  uint32_t multi_backoff_ticks = 120u;
  uint32_t multi_backoff_max_ticks = 600u;
  uint32_t multi_level_decay_ticks = 120u;
  uint32_t late_streak_threshold = 2u;
  uint32_t late_cooldown_ticks = 30u;
  uint32_t late_cooldown_max_ticks = 240u;
  uint32_t probe_interval = 60u;
  double multi_cpu_limit_ms = 2.5;
  uint32_t multi_cpu_streak_threshold = 4u;
  uint32_t rollback_window_swaps = 30u;
  uint32_t rollback_stepdown_count = 3u;
  uint32_t rollback_storm_count = 8u;
  uint32_t rollback_cooldown_ticks = 20u;
};

// Fence-driven adaptive headroom guard for SDL_GPU (no hardware timestamp queries).
// Mirrors rex::gpu::unlocked::BudgetGuard's asymmetric EWMA, exponential backoff, miss window,
// CPU-recording guard, and rollback-drain ring semantics, extended up to kMaxNativeExtraPasses (5).
class NativeBudgetGuard {
 public:
  explicit NativeBudgetGuard(NativeBudgetConfig cfg = {}) noexcept : cfg_(cfg) {}

  void Reset() noexcept {
    have_real_ = false;
    have_pred_ = false;
    have_pred_cpu_ = false;
    real_est_ms_ = 0.0;
    pred_est_ms_ = 0.0;
    pred_cpu_est_ms_ = 0.0;
    skipped_streak_ = 0u;
    cooldown_ = 0u;
    last_extra_ = 1u;
    max_extra_cap_ = kMaxNativeExtraPasses;
    multi_backoff_ = 0u;
    multi_backoff_level_ = 0u;
    multi_failed_extra_ = 0u;
    multi_steady_ticks_ = 0u;
    multi_unproven_ = false;
    consecutive_late_ticks_ = 0u;
    consecutive_heavy_cpu_ticks_ = 0u;
    late_backoff_level_ = 0u;
    ClearMisses();
    ClearRollbackDrains();
  }

  void OnSceneEnter() noexcept { Reset(); }

  void ObserveRealFrame(double real_cpu_ms, double real_fence_wall_ms) noexcept {
    if (!IsValidMs(real_cpu_ms) || !IsValidMs(real_fence_wall_ms)) {
      return;
    }
    const double total_ms = std::min(real_cpu_ms + real_fence_wall_ms, cfg_.tick_ms * 2.0);
    if (!have_real_) {
      real_est_ms_ = total_ms;
      have_real_ = true;
      return;
    }
    UpdateEwma(real_est_ms_, total_ms);
  }

  void ObservePredFrame(double pred_cpu_ms,
                        double pred_fence_wall_ms,
                        uint32_t extra_count) noexcept {
    bool updated_any = false;
    if (IsValidMs(pred_fence_wall_ms)) {
      const double clamped_wall = std::min(pred_fence_wall_ms, cfg_.tick_ms * 2.0);
      if (!have_pred_) {
        pred_est_ms_ = clamped_wall;
        have_pred_ = true;
      } else {
        UpdateEwma(pred_est_ms_, clamped_wall);
      }
      updated_any = true;
    }
    if (IsValidMs(pred_cpu_ms)) {
      const double clamped_cpu = std::min(pred_cpu_ms, cfg_.tick_ms * 2.0);
      if (!have_pred_cpu_) {
        pred_cpu_est_ms_ = clamped_cpu;
        have_pred_cpu_ = true;
      } else {
        UpdateEwma(pred_cpu_est_ms_, clamped_cpu);
      }
      updated_any = true;

      const uint32_t count = (extra_count == 0u) ? 1u : std::min(extra_count, kMaxNativeExtraPasses);
      if (count <= 1u || count > max_extra_cap_) {
        consecutive_heavy_cpu_ticks_ = 0u;
      } else if (pred_cpu_ms > cfg_.multi_cpu_limit_ms) {
        ++consecutive_heavy_cpu_ticks_;
        const bool unproven_over = multi_unproven_ && count == max_extra_cap_;
        if (unproven_over || consecutive_heavy_cpu_ticks_ >= cfg_.multi_cpu_streak_threshold) {
          StepDownMulti(count);
          consecutive_heavy_cpu_ticks_ = 0u;
        }
      } else {
        consecutive_heavy_cpu_ticks_ = 0u;
      }
    }
    if (updated_any) {
      skipped_streak_ = 0u;
    }
  }

  void NoteSubmittedExtra(uint32_t extra_count) noexcept {
    last_extra_ = (extra_count == 0u) ? 1u : std::min(extra_count, kMaxNativeExtraPasses);
    if (cfg_.probe_interval > 0u && skipped_streak_ >= cfg_.probe_interval) {
      // Recovery probe: clear stale pre-skip spikes (both GPU and CPU EWMAs) so
      // DecidePredictedSlotAction allows the probe to execute and measure fresh costs.
      if (have_pred_) {
        const double probe_reset_ms = have_real_ ? std::max(real_est_ms_ * 0.75, 1.5) : 2.0;
        pred_est_ms_ = std::min(pred_est_ms_, probe_reset_ms);
      }
      if (have_pred_cpu_) {
        pred_cpu_est_ms_ = std::min(pred_cpu_est_ms_, 1.5);
      }
      skipped_streak_ = 0u;
    }
    if (multi_backoff_ > 0u) {
      --multi_backoff_;
      if (multi_backoff_ == 0u && max_extra_cap_ < kMaxNativeExtraPasses) {
        ++max_extra_cap_;
        multi_unproven_ = true;
        if (max_extra_cap_ < kMaxNativeExtraPasses) {
          multi_backoff_ = cfg_.multi_backoff_ticks;
        }
      }
    }
  }

  // Callers must pass disjoint counts (late_or_dropped_count excludes gpu_busy_skips).
  void NoteTickPacing(uint32_t extra_count,
                      uint32_t presented_count,
                      uint32_t late_or_dropped_count,
                      uint32_t gpu_busy_skips) noexcept {
    if (extra_count == 0u) {
      return;
    }
    const uint32_t count = std::min(extra_count, kMaxNativeExtraPasses);
    const uint32_t unpresented = (presented_count < count) ? (count - presented_count) : 0u;
    const uint64_t reported_misses =
        static_cast<uint64_t>(late_or_dropped_count) + static_cast<uint64_t>(gpu_busy_skips);
    const uint32_t missed =
        static_cast<uint32_t>(std::min<uint64_t>(reported_misses, static_cast<uint64_t>(unpresented)));
    if (count > 1u) {
      consecutive_late_ticks_ = 0u;
      if (missed == 0u && presented_count >= count) {
        late_backoff_level_ = 0u;
      }
      if (NoteMisses(count, missed)) {
        ++late_bumps_;
      }
      return;
    }
    if (missed == 0u) {
      if (presented_count > 0u) {
        consecutive_late_ticks_ = 0u;
        late_backoff_level_ = 0u;
      }
      return;
    }
    ++consecutive_late_ticks_;
    if (late_backoff_level_ > 0u || consecutive_late_ticks_ >= cfg_.late_streak_threshold) {
      ++late_bumps_;
      consecutive_late_ticks_ = 0u;
      const uint32_t shift = std::min<uint32_t>(late_backoff_level_, 4u);
      const uint32_t scaled = cfg_.late_cooldown_ticks << shift;
      const uint32_t backoff = std::min<uint32_t>(scaled, cfg_.late_cooldown_max_ticks);
      cooldown_ = std::max(cooldown_, backoff);
      if (late_backoff_level_ < 4u) {
        ++late_backoff_level_;
      }
    }
  }

  void NoteRealFrameAcquireStall(double acquire_ms) noexcept {
    if (!IsValidMs(acquire_ms) || !(acquire_ms >= cfg_.acquire_stall_threshold_ms)) {
      return;
    }
    ++stall_bumps_;
    const uint32_t effective_extra = std::min(last_extra_, max_extra_cap_);
    if (effective_extra > 1u) {
      StepDownMulti(effective_extra);
      return;
    }
    cooldown_ = std::max(cooldown_, cfg_.stall_cooldown_ticks);
    const double clamped_acquire = std::min(acquire_ms, cfg_.tick_ms * 2.0);
    if (have_pred_) {
      pred_est_ms_ = std::min(pred_est_ms_ + clamped_acquire * 0.5, cfg_.tick_ms * 2.0);
    } else {
      pred_est_ms_ = std::max(pred_est_ms_,
                              cfg_.tick_ms - cfg_.margin_one_ms - cfg_.next_tick_guard_ms);
      have_pred_ = true;
    }
  }

  void NoteRollbackDrain(uint32_t current_swap, uint32_t target_extra) noexcept {
    if (target_extra == 0u) {
      return;
    }
    rb_swaps_[rb_next_] = current_swap;
    rb_next_ = (rb_next_ + 1u) % kRollbackRing;
    if (rb_count_ < kRollbackRing) {
      ++rb_count_;
    }
    uint32_t recent = 0u;
    for (uint32_t i = 0u; i < rb_count_; ++i) {
      if ((current_swap - rb_swaps_[i]) <= cfg_.rollback_window_swaps) {
        ++recent;
      }
    }
    const uint32_t effective_cap = std::min(max_extra_cap_, target_extra);
    if (effective_cap > 1u) {
      if (recent >= cfg_.rollback_stepdown_count) {
        ++rollback_bumps_;
        StepDownMulti(effective_cap);
        ClearRollbackDrains();
      }
    } else {
      if (recent >= cfg_.rollback_storm_count) {
        ++rollback_bumps_;
        cooldown_ = std::max(cooldown_, cfg_.rollback_cooldown_ticks);
        ClearRollbackDrains();
      }
    }
  }

  void NoteSkipped() noexcept {
    ++skips_;
    if (cooldown_ > 0u) {
      --cooldown_;
    } else {
      ++skipped_streak_;
    }
    if (have_pred_) {
      const double floor_ms = have_real_ ? real_est_ms_ * 0.75 : 0.5;
      pred_est_ms_ = std::max(floor_ms, pred_est_ms_ * cfg_.skip_decay);
    }
    if (have_pred_cpu_) {
      pred_cpu_est_ms_ = std::max(0.25, pred_cpu_est_ms_ * cfg_.skip_decay);
    }
  }

  uint32_t AllowedExtraPasses(uint32_t target_extra) const noexcept {
    const uint32_t clamped_target = std::min(target_extra, kMaxNativeExtraPasses);
    if (clamped_target == 0u || cooldown_ > 0u) {
      return 0u;
    }
    if (!have_real_ || !have_pred_) {
      if (have_real_ &&
          real_est_ms_ * 1.85 + cfg_.margin_one_ms + cfg_.next_tick_guard_ms > cfg_.tick_ms) {
        return 0u;
      }
      return 1u;
    }
    const double pred_cost = std::max(EstimatedPredTotalMs(), 0.25);
    const double pred_cpu = have_pred_cpu_ ? pred_cpu_est_ms_ : 0.0;
    const double slot_gpu_guard_ms = static_cast<double>(kSlotGpuGuardNs) * 1e-6;
    const double avail_one =
        cfg_.tick_ms - cfg_.margin_one_ms - cfg_.next_tick_guard_ms - real_est_ms_;
    // Slot 0 of a 1-pass schedule fires at tick_ms / 2; require both total pred_cost (against
    // kSlotGpuGuardNs) and pred_cpu (against next_tick_guard_ms) to fit within the remaining
    // half-tick so AllowedExtraPasses never schedules a slot that DecidePredictedSlotAction
    // deterministically rejects as kCancelPastGuard.
    const double slot0_fit_ms = cfg_.tick_ms * 0.5 - slot_gpu_guard_ms;
    const double slot0_cpu_fit_ms = cfg_.tick_ms * 0.5 - cfg_.next_tick_guard_ms;
    const double max_one_cost = std::min(avail_one, slot0_fit_ms);
    if (pred_cost <= max_one_cost && pred_cpu <= slot0_cpu_fit_ms) {
      const uint32_t capped_target = std::min(clamped_target, max_extra_cap_);
      if (capped_target <= 1u) {
        return 1u;
      }
      const double avail_multi =
          cfg_.tick_ms - cfg_.margin_multi_ms - cfg_.next_tick_guard_ms - real_est_ms_;
      if (pred_cost > avail_multi) {
        return 1u;
      }
      const double fit = std::floor(avail_multi / pred_cost);
      uint32_t total = (fit >= 1.0) ? static_cast<uint32_t>(fit) : 1u;
      total = std::min(capped_target, total);
      // Ensure the final slot (firing at tick_ms * total / (total + 1)) fits both the GPU guard
      // (kSlotGpuGuardNs) and UI guard (next_tick_guard_ms) checked by DecidePredictedSlotAction.
      while (total > 1u) {
        const double slot_rem_ms = cfg_.tick_ms / static_cast<double>(total + 1u);
        const double last_slot_gpu_rem_ms = slot_rem_ms - slot_gpu_guard_ms;
        const double last_slot_ui_rem_ms = slot_rem_ms - cfg_.next_tick_guard_ms;
        if (pred_cost <= last_slot_gpu_rem_ms && pred_cpu <= last_slot_ui_rem_ms) {
          break;
        }
        --total;
      }
      return total;
    }
    if (cfg_.probe_interval > 0u && skipped_streak_ >= cfg_.probe_interval && avail_one >= 1.5) {
      return 1u;
    }
    return 0u;
  }

  double EstimatedPredTotalMs() const noexcept {
    if (have_pred_ && have_pred_cpu_) {
      return pred_est_ms_ + pred_cpu_est_ms_;
    }
    if (have_pred_) {
      return pred_est_ms_;
    }
    if (have_pred_cpu_) {
      return pred_cpu_est_ms_;
    }
    if (have_real_) {
      return std::max(real_est_ms_, 2.0);
    }
    return 4.0;
  }

  uint32_t max_extra_cap() const noexcept { return max_extra_cap_; }
  double real_est_ms() const noexcept { return real_est_ms_; }
  double pred_est_ms() const noexcept { return pred_est_ms_; }
  double pred_cpu_est_ms() const noexcept { return pred_cpu_est_ms_; }
  uint32_t cooldown() const noexcept { return cooldown_; }
  uint64_t skips() const noexcept { return skips_; }
  uint64_t stall_bumps() const noexcept { return stall_bumps_; }
  uint64_t late_bumps() const noexcept { return late_bumps_; }
  uint64_t rollback_bumps() const noexcept { return rollback_bumps_; }

 private:
  static bool IsValidMs(double ms) noexcept { return ms >= 0.0 && std::isfinite(ms); }

  void UpdateEwma(double& est, double sample) const noexcept {
    const double alpha = (sample > est) ? cfg_.rise_alpha : cfg_.fall_alpha;
    est += alpha * (sample - est);
  }

  bool NoteMisses(uint32_t count, uint32_t missed) noexcept {
    if (count > max_extra_cap_) {
      return false;
    }
    const uint8_t share = static_cast<uint8_t>((missed * kAllMissed) / count);
    miss_sum_ += static_cast<uint32_t>(share) - static_cast<uint32_t>(misses_[miss_next_]);
    misses_[miss_next_] = share;
    miss_next_ = (miss_next_ + 1u) % kMissWindow;
    const bool failed_again = multi_unproven_ && count == max_extra_cap_ && missed == count;
    if (failed_again || miss_sum_ * 3u >= kMissWindow * kAllMissed) {
      StepDownMulti(count);
      return true;
    }
    if (count == max_extra_cap_) {
      multi_unproven_ = false;
    }
    if (multi_backoff_level_ > 0u && count >= multi_failed_extra_ &&
        ++multi_steady_ticks_ >= cfg_.multi_level_decay_ticks) {
      multi_steady_ticks_ = 0u;
      --multi_backoff_level_;
    }
    return false;
  }

  void StepDownMulti(uint32_t failed_extra) noexcept {
    max_extra_cap_ = (failed_extra > 1u) ? (failed_extra - 1u) : 1u;
    const uint32_t shift = std::min<uint32_t>(multi_backoff_level_, 4u);
    const uint32_t scaled = cfg_.multi_backoff_ticks << shift;
    multi_backoff_ =
        std::max(multi_backoff_, std::min<uint32_t>(scaled, cfg_.multi_backoff_max_ticks));
    if (multi_backoff_level_ < 4u) {
      ++multi_backoff_level_;
    }
    multi_failed_extra_ = failed_extra;
    multi_steady_ticks_ = 0u;
    multi_unproven_ = false;
    ClearMisses();
  }

  void ClearMisses() noexcept {
    misses_.fill(0u);
    miss_sum_ = 0u;
    miss_next_ = 0u;
  }

  void ClearRollbackDrains() noexcept {
    rb_swaps_.fill(0u);
    rb_count_ = 0u;
    rb_next_ = 0u;
  }

  static constexpr uint32_t kMissWindow = 16u;
  static constexpr uint32_t kAllMissed = 60u;  // LCM(1..5): exact share for extra_count 1..5
  static constexpr uint32_t kRollbackRing = 16u;

  NativeBudgetConfig cfg_{};
  bool have_real_ = false;
  bool have_pred_ = false;
  bool have_pred_cpu_ = false;
  double real_est_ms_ = 0.0;
  double pred_est_ms_ = 0.0;
  double pred_cpu_est_ms_ = 0.0;
  uint32_t skipped_streak_ = 0u;
  uint32_t cooldown_ = 0u;
  uint32_t last_extra_ = 1u;
  uint32_t max_extra_cap_ = kMaxNativeExtraPasses;
  uint32_t multi_backoff_ = 0u;
  uint32_t multi_backoff_level_ = 0u;
  uint32_t multi_failed_extra_ = 0u;
  uint32_t multi_steady_ticks_ = 0u;
  bool multi_unproven_ = false;
  uint32_t consecutive_late_ticks_ = 0u;
  uint32_t consecutive_heavy_cpu_ticks_ = 0u;
  std::array<uint8_t, kMissWindow> misses_{};
  uint32_t miss_sum_ = 0u;
  uint32_t miss_next_ = 0u;
  std::array<uint32_t, kRollbackRing> rb_swaps_{};
  uint32_t rb_count_ = 0u;
  uint32_t rb_next_ = 0u;
  uint32_t late_backoff_level_ = 0u;
  uint64_t skips_ = 0u;
  uint64_t stall_bumps_ = 0u;
  uint64_t late_bumps_ = 0u;
  uint64_t rollback_bumps_ = 0u;
};

enum class NativeSlotDecision : uint8_t {
  kWait = 0,
  kPresentNow,
  kSkipBusyGpu,
  kSkipLate,
  kPreemptedByReal,
  kCancelPastGuard,
};

struct NativeSlotEvalInput {
  bool has_pending_real_frame = false;
  bool rollback_cancelled = false;
  bool prev_pred_fence_pending = false;
  bool real_fence_pending = false;
  int64_t now_ns = 0;
  int64_t real_swap_ns = 0;
  int64_t slot_target_ns = 0;
  int64_t slot_latest_ns = 0;
  int64_t est_pred_total_ns = 0;
  int64_t est_pred_cpu_ns = 0;
};

constexpr NativeSlotDecision DecidePredictedSlotAction(const NativeSlotEvalInput& in) noexcept {
  if (in.has_pending_real_frame || in.rollback_cancelled) {
    return NativeSlotDecision::kPreemptedByReal;
  }
  const int64_t est_total = (in.est_pred_total_ns > 0) ? in.est_pred_total_ns : 0;
  const int64_t est_cpu = (in.est_pred_cpu_ns > 0) ? in.est_pred_cpu_ns : 0;
  constexpr int64_t kUiGuardBudgetNs = kTickDurationNs - kNextTickGuardNs;
  constexpr int64_t kGpuGuardBudgetNs = kTickDurationNs - kSlotGpuGuardNs;
  if (est_cpu >= kUiGuardBudgetNs || est_total >= kGpuGuardBudgetNs) {
    return NativeSlotDecision::kCancelPastGuard;
  }
  const int64_t elapsed_ns = (in.now_ns >= in.real_swap_ns) ? (in.now_ns - in.real_swap_ns) : 0;
  // Latency Invariant #1: UI thread must finish recording >= kNextTickGuardNs (2.0 ms) before the
  // next 60 Hz guest swap, and GPU must finish >= kSlotGpuGuardNs (0.5 ms) before the next guest
  // swap (~2.0 ms before the next real frame reaches the GPU).
  if (elapsed_ns > (kUiGuardBudgetNs - est_cpu) || elapsed_ns > (kGpuGuardBudgetNs - est_total)) {
    return NativeSlotDecision::kCancelPastGuard;
  }
  if (in.now_ns < in.slot_target_ns) {
    return NativeSlotDecision::kWait;
  }
  if (in.prev_pred_fence_pending) {
    return NativeSlotDecision::kSkipBusyGpu;
  }
  if (in.now_ns > in.slot_latest_ns) {
    return NativeSlotDecision::kSkipLate;
  }
  if (in.real_fence_pending) {
    return NativeSlotDecision::kWait;
  }
  return NativeSlotDecision::kPresentNow;
}

constexpr float PredictedSlotFraction(uint32_t pass_idx,
                                      uint32_t extra_count,
                                      float override_t = 0.0f) noexcept {
  if (override_t > 0.0f) {
    return (override_t < 1.0f) ? override_t : 1.0f;
  }
  const uint32_t n = (extra_count == 0u) ? 1u : extra_count;
  const uint32_t idx = (pass_idx < n) ? pass_idx : (n - 1u);
  return static_cast<float>(idx + 1u) / static_cast<float>(n + 1u);
}

constexpr int64_t PredictedSlotTargetNs(int64_t anchor_ns,
                                        uint32_t pass_idx,
                                        uint32_t extra_count) noexcept {
  if consteval {
    const uint32_t n = (extra_count == 0u) ? 1u : extra_count;
    return anchor_ns + (1000000000LL * static_cast<int64_t>(pass_idx + 1u)) /
                           static_cast<int64_t>(60u * (n + 1u));
  } else {
    return rex::gpu::unlocked::SlotTarget(anchor_ns, pass_idx, extra_count,
                                          rex::gpu::unlocked::PaceLimits{1000000000LL});
  }
}

constexpr int64_t PredictedSlotLatestNs(int64_t anchor_ns,
                                        uint32_t pass_idx,
                                        uint32_t extra_count) noexcept {
  if consteval {
    const uint32_t n = (extra_count == 0u) ? 1u : extra_count;
    return anchor_ns + (1000000000LL * static_cast<int64_t>(2u * pass_idx + 3u)) /
                           static_cast<int64_t>(120u * (n + 1u));
  } else {
    return rex::gpu::unlocked::SlotLatest(anchor_ns, pass_idx, extra_count,
                                          rex::gpu::unlocked::PaceLimits{1000000000LL});
  }
}

}  // namespace doa4::native_render
