#include "rollback/rb_render_skip.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string_view>

namespace doa4::rb::render_skip {

uint32_t ParseSkipMask(const char* env_value) {
  if (env_value == nullptr || env_value[0] == '\0') return kDefaultMask;
  const std::string_view v(env_value);
  if (v == "1" || v == "on" || v == "true" || v == "all") return kAllBits;
  if (v == "0" || v == "off" || v == "false" || v == "none") return 0u;
  int base = 10;
  const char* digits = env_value;
  if (v.size() > 2 && v[0] == '0' && (v[1] == 'x' || v[1] == 'X')) {
    base = 16;
    digits = env_value + 2;
  }
  if (*digits == '\0') return kDefaultMask;
  char* end = nullptr;
  const unsigned long parsed = std::strtoul(digits, &end, base);
  if (end == digits || end == nullptr || *end != '\0') return kDefaultMask;
  return static_cast<uint32_t>(parsed) & kAllBits;
}

uint32_t ResolveSkipMask(const char* env_value, bool data_sweep_active) {
  if (env_value != nullptr && env_value[0] != '\0') {
    return ParseSkipMask(env_value);
  }
  return data_sweep_active ? 0u : kDefaultMask;
}

bool ParseProfileSwitch(const char* env_value) {
  if (env_value == nullptr || env_value[0] == '\0') return false;
  const std::string_view v(env_value);
  return v == "1" || v == "on" || v == "true";
}

const char* PhaseName(Phase p) {
  switch (p) {
    case Phase::kFrameTotal: return "total";
    case Phase::kBeginTargets: return "begin_rt";
    case Phase::kFiberTasks: return "fiber_tasks";
    case Phase::kResNet: return "res_net";
    case Phase::kStageBegin: return "stage_begin";
    case Phase::kFighterUpdate: return "fighter_upd";
    case Phase::kSound: return "sound";
    case Phase::kStageCallback: return "stage_cb";
    case Phase::kStagePreDraw: return "stage_pre";
    case Phase::kBeginTile: return "begin_tile";
    case Phase::kStageUpdate: return "stage_upd";
    case Phase::kFighterDraw: return "fighter_draw";
    case Phase::kFighterFxDraw: return "fighter_fx";
    case Phase::kLobbyActors: return "lobby_act";
    case Phase::kFlushDrawList: return "flush_draws";
    case Phase::kWorkerWait: return "worker_wait";
    case Phase::kWorkerJoin: return "worker_join";
    case Phase::kVsmCommit: return "vsm";
    case Phase::kEndTile: return "end_tile";
    case Phase::kPostProcess: return "post";
    case Phase::kHudDraw: return "hud";
    case Phase::kFramePresent: return "present";
    case Phase::kLaneA: return "lane_a";
    case Phase::kLaneB: return "lane_b";
    case Phase::kFreeWorkers: return "cloth_workers";
    case Phase::kWorkerMorph: return "w_morph";
    case Phase::kWorkerModelStep: return "w_model";
    case Phase::kWorkerNormals: return "w_normals";
    case Phase::kWorkerVertexCopy: return "w_vcopy";
    case Phase::kWorkerClothWrite: return "w_cloth_vb";
    case Phase::kCut: return "cut";
    case Phase::kCutPark: return "cut_park";
    case Phase::kCutThreadSets: return "cut_nv";
    case Phase::kCutBoundary: return "cut_boundary";
    case Phase::kCutHostSnap: return "cut_hostsnap";
    case Phase::kCutBlock: return "cut_block";
    case Phase::kCount: break;
  }
  return "?";
}

void PhaseProfiler::Record(Phase phase, bool is_discard, uint64_t us) {
  const size_t idx = static_cast<size_t>(phase);
  if (idx >= kPhaseCount) return;
  PhaseStat& st = is_discard ? discard_[idx] : live_[idx];
  ++st.calls;
  st.us_sum += us;
  if (us > st.us_max) st.us_max = us;
}

PhaseStat PhaseProfiler::Stat(Phase phase, bool is_discard) const {
  const size_t idx = static_cast<size_t>(phase);
  if (idx >= kPhaseCount) return {};
  return is_discard ? discard_[idx] : live_[idx];
}

void PhaseProfiler::Reset() {
  discard_ = {};
  live_ = {};
}

std::string PhaseProfiler::FormatLine(bool is_discard, uint32_t skip_mask) const {
  const auto& arr = is_discard ? discard_ : live_;
  const uint64_t frames = arr[static_cast<size_t>(Phase::kFrameTotal)].calls;
  char buf[1024];
  int pos = std::snprintf(buf, sizeof buf, "[rb-prof] kind=%s skip=0x%02X frames=%llu",
                          is_discard ? "resim" : "live", static_cast<unsigned>(skip_mask),
                          static_cast<unsigned long long>(frames));
  for (size_t i = 0; i < kPhaseCount && pos > 0 && static_cast<size_t>(pos) < sizeof buf; ++i) {
    const PhaseStat& st = arr[i];
    if (st.calls == 0 && i != static_cast<size_t>(Phase::kFrameTotal)) continue;
    const uint64_t denom = frames > 0 ? frames : st.calls;
    const uint64_t avg = denom > 0 ? (st.us_sum / denom) : 0;
    if (i == static_cast<size_t>(Phase::kFrameTotal)) {
      pos += std::snprintf(buf + pos, sizeof buf - static_cast<size_t>(pos), " %s=%lluus(max=%llu)",
                           PhaseName(static_cast<Phase>(i)), static_cast<unsigned long long>(avg),
                           static_cast<unsigned long long>(st.us_max));
    } else {
      pos += std::snprintf(buf + pos, sizeof buf - static_cast<size_t>(pos), " %s=%lluus",
                           PhaseName(static_cast<Phase>(i)), static_cast<unsigned long long>(avg));
    }
  }
  return std::string(buf);
}

}  // namespace doa4::rb::render_skip
