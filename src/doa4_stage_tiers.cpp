// Alternate Stage Tier Starting Points pure core implementation (doa4_stage_tiers.h).
#include "doa4_stage_tiers.h"

namespace doa4::stage_tiers {

namespace {

uint32_t ReadBe32(std::span<const uint8_t> buf, size_t at) {
  return (static_cast<uint32_t>(buf[at + 0]) << 24) | (static_cast<uint32_t>(buf[at + 1]) << 16) |
         (static_cast<uint32_t>(buf[at + 2]) << 8) | static_cast<uint32_t>(buf[at + 3]);
}

}  // namespace

std::optional<uint8_t> ToggleStageTier(uint8_t stage_id) {
  for (const auto& pair : kStageTierPairs) {
    if (stage_id == pair.upper_id) return pair.lower_id;
    if (stage_id == pair.lower_id) return pair.upper_id;
  }
  return std::nullopt;
}

std::optional<uint8_t> ParentUpperStage(uint8_t stage_id) {
  for (const auto& pair : kStageTierPairs) {
    if (stage_id == pair.lower_id) return pair.upper_id;
  }
  return std::nullopt;
}

uint32_t NormalizeForStageList(uint32_t stage_id) {
  if (stage_id >= 0x100u) return stage_id;
  if (const auto parent = ParentUpperStage(static_cast<uint8_t>(stage_id))) {
    return *parent;
  }
  return stage_id;
}

bool IsLowerTierStage(uint8_t stage_id) { return ParentUpperStage(stage_id).has_value(); }

bool HasAlternateTier(uint8_t stage_id) { return ToggleStageTier(stage_id).has_value(); }

SelectViewerRole ResolveViewerRole(bool select_locked, bool in_online, bool is_mode3, uint64_t local_xuid,
                                   uint64_t picker_xuid) {
  if (select_locked) return SelectViewerRole::kSpectator;
  if (!in_online || is_mode3) return SelectViewerRole::kPicker;
  if (local_xuid != 0u && local_xuid == picker_xuid) return SelectViewerRole::kPicker;
  return SelectViewerRole::kSharedOpponent;
}

std::optional<TierBadge> BadgeForStage(uint8_t stage_id, SelectViewerRole role) {
  for (const auto& pair : kStageTierPairs) {
    if (stage_id == pair.upper_id) {
      if (role == SelectViewerRole::kPicker) {
        return TierBadge{pair.picker_upper, false};
      }
      return std::nullopt;
    }
    if (stage_id == pair.lower_id) {
      switch (role) {
        case SelectViewerRole::kPicker:
          return TierBadge{pair.picker_lower, true};
        case SelectViewerRole::kSharedOpponent:
          return TierBadge{pair.opponent_lower, true};
        case SelectViewerRole::kSpectator:
          return TierBadge{pair.spectator_lower, true};
      }
    }
  }
  return std::nullopt;
}

bool ShouldProcessTierToggle(bool select_locked, uint32_t scene_state, uint32_t prev_cursor, uint32_t cur_cursor,
                             uint32_t prev_exit, uint32_t cur_exit) {
  if (select_locked) return false;
  if (scene_state != 0u && scene_state != 1u) return false;
  if (prev_cursor != cur_cursor) return false;
  if (prev_exit != cur_exit) return false;
  return true;
}

bool StageTableHasEnabledParent(std::span<const uint8_t> table_bytes, uint8_t lower_stage_id) {
  const auto parent = ParentUpperStage(lower_stage_id);
  if (!parent) return false;
  constexpr size_t kEntryStride = 16u;
  constexpr size_t kStatusOffset = 12u;
  constexpr uint32_t kStatusEnabled = 3u;
  for (size_t off = 0; off + kEntryStride <= table_bytes.size(); off += kEntryStride) {
    if (table_bytes[off] == *parent && ReadBe32(table_bytes, off + kStatusOffset) == kStatusEnabled) {
      return true;
    }
  }
  return false;
}

bool ShouldKeepLowerTierOnSparringReset(uint8_t match_start_stage, uint8_t active_stage) {
  return IsLowerTierStage(match_start_stage) && active_stage == match_start_stage;
}

std::optional<StageSpawn> CustomLowerTierSpawn(uint8_t /*stage_id*/) { return std::nullopt; }

std::optional<int16_t> CustomLowerTierPreviewCamera(uint8_t /*stage_id*/) { return std::nullopt; }

}  // namespace doa4::stage_tiers
