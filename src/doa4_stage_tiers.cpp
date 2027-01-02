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

std::optional<uint8_t> CycleStageVariant(uint8_t stage_id, int direction) {
  if (direction == 0) return std::nullopt;
  for (const auto& pair : kStageTierPairs) {
    if (stage_id == pair.upper_id) return pair.lower_id;
    if (stage_id == pair.lower_id) return pair.upper_id;
  }
  if (stage_id == kStageGreatHallNormal) return kStageGreatHallBurning;
  if (stage_id == kStageGreatHallBurning) return kStageGreatHallNormal;

  constexpr std::array<uint8_t, 3> kHeliportCycle = {
      kStageHeliportNormal,
      kStageHeliportProgressive,
      kStageHeliportInferno,
  };
  for (size_t i = 0; i < kHeliportCycle.size(); ++i) {
    if (stage_id == kHeliportCycle[i]) {
      const size_t next = (direction > 0) ? ((i + 1u) % kHeliportCycle.size())
                                          : ((i + kHeliportCycle.size() - 1u) % kHeliportCycle.size());
      return kHeliportCycle[next];
    }
  }
  return std::nullopt;
}

std::optional<uint8_t> ToggleStageTier(uint8_t stage_id) { return CycleStageVariant(stage_id, 1); }

std::optional<uint8_t> ParentUpperStage(uint8_t stage_id) {
  for (const auto& pair : kStageTierPairs) {
    if (stage_id == pair.lower_id) return pair.upper_id;
  }
  for (const auto& entry : kStoryStageEntries) {
    if (stage_id == entry.virtual_id) return entry.parent_id;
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

bool IsLowerTierStage(uint8_t stage_id) {
  for (const auto& pair : kStageTierPairs) {
    if (stage_id == pair.lower_id) return true;
  }
  return false;
}

bool IsStoryVariantStage(uint8_t stage_id) { return StoryVariantForStage(stage_id) != StoryVariant::kNone; }

bool IsAlternateStage(uint8_t stage_id) { return ParentUpperStage(stage_id).has_value(); }

bool HasAlternateTier(uint8_t stage_id) { return CycleStageVariant(stage_id, 1).has_value(); }

uint8_t RealStageId(uint8_t stage_id) {
  for (const auto& entry : kStoryStageEntries) {
    if (stage_id == entry.virtual_id) return entry.parent_id;
  }
  return stage_id;
}

StoryVariant StoryVariantForStage(uint8_t stage_id) {
  for (const auto& entry : kStoryStageEntries) {
    if (stage_id == entry.virtual_id) return entry.variant;
  }
  return StoryVariant::kNone;
}

std::optional<StorySpoofParams> StorySpoofFor(StoryVariant variant, uint8_t active_real_stage) {
  switch (variant) {
    case StoryVariant::kGreatHallBurning:
      if (active_real_stage == kStageGreatHallNormal) {
        return StorySpoofParams{3u, 7u, 0x07u};  // Story Mode, Helena Round 7 (burning Great Hall)
      }
      return std::nullopt;
    case StoryVariant::kHeliportProgressive:
      if (active_real_stage == kStageHeliportNormal) {
        return StorySpoofParams{3u, 6u, 0x07u};  // Story Mode, Helena Round 6 (3 fires + 93 timed events)
      }
      return std::nullopt;
    case StoryVariant::kHeliportInferno:
      if (active_real_stage == kStageHeliportNormal) {
        return StorySpoofParams{3u, 6u, 0x00u};  // Story Mode, Zack Round 6 (all 96 fires + 18 helipad FX)
      }
      return std::nullopt;
    case StoryVariant::kNone:
    default:
      return std::nullopt;
  }
}

bool HasRandomStoryVariants(uint8_t stage_id) {
  return stage_id == kStageGreatHallNormal || stage_id == kStageHeliportNormal;
}

uint8_t RollStoryVariantOnRandom(uint8_t picked_stage, uint32_t rng_val) {
  if (picked_stage == kStageGreatHallNormal) {
    return (rng_val % 2u) == 0u ? kStageGreatHallNormal : kStageGreatHallBurning;
  }
  if (picked_stage == kStageHeliportNormal) {
    return (rng_val % 2u) == 0u ? kStageHeliportNormal : kStageHeliportInferno;
  }
  return picked_stage;
}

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
  if (stage_id == kStageGreatHallNormal) {
    if (role == SelectViewerRole::kPicker) return TierBadge{u"NORMAL: HALL", false};
    return std::nullopt;
  }
  if (stage_id == kStageHeliportNormal) {
    if (role == SelectViewerRole::kPicker) return TierBadge{u"NORMAL: HELIPORT", false};
    return std::nullopt;
  }
  for (const auto& entry : kStoryStageEntries) {
    if (stage_id == entry.virtual_id) {
      switch (role) {
        case SelectViewerRole::kPicker:
          return TierBadge{entry.picker_label, true};
        case SelectViewerRole::kSharedOpponent:
          return TierBadge{entry.opponent_label, true};
        case SelectViewerRole::kSpectator:
          return TierBadge{entry.spectator_label, true};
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

int CleanUpDownDirection(uint32_t held_word, uint32_t edge_word) {
  if ((held_word & kLeftRightMask) != 0u || (edge_word & kLeftRightMask) != 0u) return 0;
  const bool up = (edge_word & kUpEdgeMask) != 0u;
  const bool down = (edge_word & kDownEdgeMask) != 0u;
  if (up && !down) return -1;
  if (down) return 1;
  return 0;
}

bool HasCleanUpDownToggle(uint32_t held_word, uint32_t edge_word) {
  return CleanUpDownDirection(held_word, edge_word) != 0;
}

bool StageTableHasEnabledParent(std::span<const uint8_t> table_bytes, uint8_t alt_stage_id) {
  const auto parent = ParentUpperStage(alt_stage_id);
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
  if (scene_state == 0u || scene_state == 1u) {
    return exit_reason == kSelectExitNone;
  }
  if (scene_state == 2u) {
    // Stage Select stays on screen rendering the live 3D stage preview during its 30-frame confirm fade-out
    // until sub_825381A0 finishes the scene and clears the preview camera TTL.
    return exit_reason == kSelectExitConfirm || exit_reason == kSelectExitNone;
  }
  if (scene_state == 3u) {
    // Likewise during the 30-frame B-cancel / abort fade-out until sub_82538178 finishes the scene.
    return exit_reason == kSelectExitNone || exit_reason == kSelectExitCancel;
  }
  return false;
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
