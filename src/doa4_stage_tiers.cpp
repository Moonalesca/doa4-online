// Alternate Stage Tier Starting Points pure core implementation (doa4_stage_tiers.h).
#include "doa4_stage_tiers.h"

#include <cmath>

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

std::optional<ThumbnailArrowLayout> ComputeThumbnailArrows(uint8_t stage_id, SelectViewerRole role,
                                                           uint8_t visible_count, uint32_t visible_slot,
                                                           float stride_x, float scroll_x) {
  if (role != SelectViewerRole::kPicker || !HasAlternateTier(stage_id)) return std::nullopt;
  if (visible_count == 0u || visible_count > 8u) return std::nullopt;
  if (visible_slot > static_cast<uint32_t>(visible_count)) return std::nullopt;
  if (!std::isfinite(stride_x) || stride_x <= 0.0f || stride_x > 640.0f) return std::nullopt;
  if (!std::isfinite(scroll_x)) return std::nullopt;

  // Matches sub_82538600 thumbnail center X on the 1280x720 virtual screen:
  // start_x + thumb_w/2 = 640 - 0.5 * (visible_count - 1) * stride_x.
  const float cx = 640.0f + (static_cast<float>(visible_slot) - 0.5f * static_cast<float>(visible_count - 1u)) *
                                stride_x +
                   scroll_x;
  if (cx < 60.0f || cx > 1220.0f) return std::nullopt;

  // Highlighted thumbnail border spans y=507..610; stage banner spans y=478..493; footer starts at y=640.
  // Sprite 0x00040060 (38x61) rotated 90 deg at scale 0.38 is ~23.2 px wide x 14.4 px tall.
  return ThumbnailArrowLayout{cx, 499.0f, 620.0f, 0.38f};
}

bool ShouldBlinkArrowsVisible(int32_t scene_blink_frame) {
  // Exact 40-frame blink phase of DOA4's native Left/Right carousel arrows in sub_82538600.
  return (scene_blink_frame % 40) < 20;
}

bool ShouldProcessTierToggle(bool select_locked, uint32_t scene_state, uint32_t prev_cursor, uint32_t cur_cursor,
                             uint32_t prev_exit, uint32_t cur_exit) {
  if (select_locked) return false;
  if (scene_state != 0u && scene_state != 1u) return false;
  if (prev_cursor != cur_cursor) return false;
  if (prev_exit != cur_exit) return false;
  return true;
}

bool HasCleanUpDownToggle(uint32_t held_word, uint32_t edge_word) {
  return (edge_word & kUpDownEdgeMask) != 0u && (held_word & kLeftRightMask) == 0u &&
         (edge_word & kLeftRightMask) == 0u;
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

bool ShouldKeepPreviewCameraActive(uint32_t scene_state, uint32_t exit_reason) {
  return (scene_state == 0u || scene_state == 1u) && exit_reason == kSelectExitNone;
}

bool ShouldApplyLowerTierPreviewCamera(uint32_t stage_select_ttl, uint8_t camera_mode, uint8_t active_stage) {
  constexpr uint8_t kCameraModePreview = 2u;
  return stage_select_ttl > 0u && camera_mode == kCameraModePreview && IsLowerTierStage(active_stage);
}

std::optional<PreviewOrbitConfig> CustomLowerTierPreviewOrbit(uint8_t stage_id) {
  switch (stage_id) {
    case 0x16u:  // Seaside Market - Beach (open sandy beach & ocean at y ~ -16, z ~ -25)
      return PreviewOrbitConfig{-5.5f, -14.8f, -25.0f, 4.6f, -13.6f, 1.6f, 0.0022f, 0.74f};
    case 0x1Du:  // Ninja Hideout - Cavern (subterranean shrine cavern at x ~ 2.5, y ~ -12, z ~ -25)
      return PreviewOrbitConfig{2.5f, -10.7f, -25.0f, 4.2f, -9.8f, 2.4f, 0.0022f, 0.76f};
    case 0x1Eu:  // Temple on the Mountain - Basement (enclosed altar hall at y ~ 0)
      return PreviewOrbitConfig{0.0f, 1.5f, 0.0f, 4.5f, 2.1f, 0.8f, 0.0022f, 0.76f};
    default:
      return std::nullopt;
  }
}

std::optional<PreviewCameraPose> ComputeLowerTierPreviewPose(uint8_t stage_id, uint32_t tick) {
  const auto orb = CustomLowerTierPreviewOrbit(stage_id);
  if (!orb) return std::nullopt;
  constexpr double kTwoPi = 6.28318530717958647692;
  const double raw_angle = static_cast<double>(orb->start_angle_rad) +
                           static_cast<double>(tick) * static_cast<double>(orb->rad_per_tick);
  double wrapped = std::fmod(raw_angle, kTwoPi);
  if (wrapped < 0.0) wrapped += kTwoPi;
  const float angle = static_cast<float>(wrapped);

  PreviewCameraPose pose{};
  pose.target[0] = orb->target_x;
  pose.target[1] = orb->target_y;
  pose.target[2] = orb->target_z;
  pose.eye[0] = orb->target_x + std::cos(angle) * orb->radius;
  pose.eye[1] = orb->eye_y;
  pose.eye[2] = orb->target_z + std::sin(angle) * orb->radius;
  pose.fov_rad = orb->fov_rad;
  pose.roll_rad = 0.0f;
  return pose;
}

}  // namespace doa4::stage_tiers
