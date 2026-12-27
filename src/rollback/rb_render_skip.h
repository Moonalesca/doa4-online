// Pure rollback render-skip bitmask & per-phase profiler (no SDK, no Windows, no guest headers).
// Host-tested by tests/host/rb_render_skip_host_test.cpp (run_rb_render_skip_test.bat).
//
// During rollback re-simulation (`rex::savestate::IsGpuDiscardActive()`), the GPU command processor
// discards all draws and swaps. This module provides an opt-in bitmask (`DOA4_RB_SKIP_RENDER`) and
// per-phase profiler (`DOA4_RB_PROFILE`) for isolating pure-graphics CPU passes. Default mask is 0
// (disabled) until individual bits are proven bit-exact under full .data verification.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace doa4::rb::render_skip {

// Bitmask of pure-graphics CPU passes eligible to skip while GPU discard is active.
inline constexpr uint32_t kStagePreDraw       = 1u << 0;  // sub_82566B80 (stage pre-draw / vtable +24)
inline constexpr uint32_t kFighterDraw        = 1u << 1;  // sub_82354EB8 (3 fighter passes x up to 4 Tag fighters)
inline constexpr uint32_t kFighterFxDraw      = 1u << 2;  // sub_82354F30 (skips sub_82733A90, keeps zeroing 0x8302BB54..68)
inline constexpr uint32_t kFlushDrawList      = 1u << 3;  // sub_824F10D8 (skips sort+flush, keeps draw-list reset)
inline constexpr uint32_t kPostProcess        = 1u << 4;  // sub_82472ED8/82451F20/824524A8/8245D718(keeps fade--)/824F3E68
inline constexpr uint32_t kHudDraw            = 1u << 5;  // sub_823886D8 (gates 0x8303B574=0 to skip 14-layer HUD draw)
inline constexpr uint32_t kDoa2uNeckArms      = 1u << 6;  // DOA2U neck_apply / neck_restore bone draw window
inline constexpr uint32_t kWorkerFighterModel = 1u << 7;  // sub_82349E50 (gfx_DrawFighterModelPassParts on 4 Tag workers)
inline constexpr uint32_t kWorkerMeshGroup    = 1u << 8;  // sub_82373E50 (gfx_DrawMeshGroupObject on 4 Tag morph workers; keeps +0x50 bit clear)
inline constexpr uint32_t kWorkerClothVb      = 1u << 9;  // sub_8235A3E8 (cloth_WriteGridToVertexBuffers on 5 cloth workers; keeps physics step)
inline constexpr uint32_t kAllBits            = (1u << 10) - 1u;
inline constexpr uint32_t kDefaultMask        = 0u;

// Parses DOA4_RB_SKIP_RENDER:
//   null / "" / "0" / "off" / "false" / "none" -> 0 (kDefaultMask)
//   "1" / "on" / "true" / "all"                -> kAllBits
//   "0x<hex>" / "0X<hex>"                      -> parsed hex & kAllBits
//   decimal digits                             -> parsed u32 & kAllBits
//   anything else                              -> kDefaultMask (0)
uint32_t ParseSkipMask(const char* env_value);

// Resolves the active skip mask: explicit env_value always wins; when unset/empty, returns kDefaultMask (0).
uint32_t ResolveSkipMask(const char* env_value, bool data_sweep_active);

// Parses DOA4_RB_PROFILE: true only for "1", "on", or "true".
bool ParseProfileSwitch(const char* env_value);

// Whether pass `bit` should be skipped right now.
inline constexpr bool ShouldSkip(uint32_t mask, uint32_t bit, bool gpu_discard_active) {
  return gpu_discard_active && ((mask & bit) != 0u);
}

enum class Phase : size_t {
  kFrameTotal = 0,
  kBeginTargets,
  kFiberTasks,
  kResNet,
  kStageBegin,
  kFighterUpdate,
  kSound,
  kStageCallback,
  kStagePreDraw,
  kBeginTile,
  kStageUpdate,
  kFighterDraw,
  kFighterFxDraw,
  kLobbyActors,
  kFlushDrawList,
  kWorkerWait,
  kWorkerJoin,
  kVsmCommit,
  kEndTile,
  kPostProcess,
  kHudDraw,
  kFramePresent,
  // Outside game_UpdateFrame's own thread: summed over the worker threads of a frame, so these can add up to more than
  // the main thread's worker_wait (two lanes and five cloth workers run beside each other).
  kLaneA,             // busy time of lane 0's workers (np_lanes_pure.h kLane), without the mid event's wait
  kLaneB,             // lane 1's
  kFreeWorkers,       // the five cloth workers
  kWorkerMorph,       // sub_82373E50 (morphed meshes)
  kWorkerModelStep,   // sub_82349E50 (chains, sheets, springs: physics, with the parts below inside it)
  kWorkerNormals,     // sub_8233A0B8 (normals of the bent meshes)
  kWorkerVertexCopy,  // sub_82344940 (vertex positions copied between meshes)
  kWorkerClothWrite,  // sub_8235A3E8 (cloth into vertex buffers)
  // Outside game_UpdateFrame: the driver's cut before the frame.
  kCut,
  kCutPark,
  kCutThreadSets,
  kCutBoundary,
  kCutHostSnap,
  kCutBlock,
  kCount,
};

const char* PhaseName(Phase p);

struct PhaseStat {
  uint64_t calls = 0;
  uint64_t us_sum = 0;
  uint64_t us_max = 0;
};

// Lightweight per-phase timing accumulator (only populated when DOA4_RB_PROFILE=1).
class PhaseProfiler {
 public:
  static constexpr size_t kPhaseCount = static_cast<size_t>(Phase::kCount);

  void Record(Phase phase, bool is_discard, uint64_t us);
  PhaseStat Stat(Phase phase, bool is_discard) const;
  uint64_t Frames(bool is_discard) const { return Stat(Phase::kFrameTotal, is_discard).calls; }
  void Reset();

  // Formats one compact telemetry line showing avg_us (and max_us for total) across all phases.
  std::string FormatLine(bool is_discard, uint32_t skip_mask) const;

 private:
  std::array<PhaseStat, kPhaseCount> discard_{};
  std::array<PhaseStat, kPhaseCount> live_{};
};

}  // namespace doa4::rb::render_skip
