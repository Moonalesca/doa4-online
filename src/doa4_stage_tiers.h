// Alternate Stage Tier Starting Points pure core module: lower-tier stage pairs,
// Stage Select toggle/normalization rules, Shared Select viewer-role classification,
// native tier badge labels/layout, Sparring Reset preservation, and optional
// lower-tier spawn/camera override tables.
// Pure standard-library C++ (no rex/ or platform headers); covered by tests/host/stage_tiers_host_test.cpp.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>

namespace doa4::stage_tiers {

struct StageTierPair {
  uint8_t upper_id;
  uint8_t lower_id;
  const char16_t* picker_upper;     // shown to local picker when on upper tier
  const char16_t* picker_lower;     // shown to local picker when on lower tier
  const char16_t* opponent_lower;   // shown to Shared Select watching opponent (banner visible below)
  const char16_t* spectator_lower;  // shown to spectators / Mode-3 Host (no stage banner visible)
};

inline constexpr std::array<StageTierPair, 3> kStageTierPairs = {{
    {0x0Eu, 0x16u, u"UPPER: MARKET", u"LOWER: BEACH", u"LOWER: BEACH", u"SEASIDE MARKET - BEACH"},
    {0x0Fu, 0x1Du, u"UPPER: HIDEOUT", u"LOWER: CAVERN", u"LOWER: CAVERN", u"NINJA HIDEOUT - CAVERN"},
    {0x10u, 0x1Eu, u"UPPER: TEMPLE", u"LOWER: BASEMENT", u"LOWER: BASEMENT", u"TEMPLE - BASEMENT"},
}};

enum class SelectViewerRole : uint8_t {
  kPicker = 0,          // offline picker, online Shared Select active picker, or online Mode-3 picker
  kSharedOpponent = 1,  // online Shared Select non-picking fighter (DAT_8310b720 == 0, XUID != picker)
  kSpectator = 2,       // online spectator or Mode-3 Host (DAT_8310b720 != 0, no stage banner)
};

struct TierBadge {
  const char16_t* text;
  bool highlighted;  // true on lower tier, false (subtle) on upper tier picker hint
};

// 1280x720 virtual UI layout for the compact native DOA4 tier pill centered above the
// Stage Select banner sprite (0x82C78258 at x=443, y=472).
struct TierBadgeLayout {
  int16_t cx = 640;
  int16_t cy = 432;
  int16_t w = 264;
  int16_t h = 44;
  float text_scale = 0.64f;
};
inline constexpr TierBadgeLayout kTierBadgeLayout{};

// 1280x720 virtual UI layout for Up/Down cursor arrows drawn above and below the
// highlighted stage thumbnail on Stage Select when the stage has an alternate tier.
// Uses native Stage Select arrow sprite 0x00040060 (38x61) rotated +90 deg (Up) and 270 deg (Down).
struct ThumbnailArrowLayout {
  float cx;
  float up_y;
  float down_y;
  float sprite_scale;
};
inline constexpr float kArrowSpriteW = 38.0f;
inline constexpr float kArrowSpriteH = 61.0f;
inline constexpr uint32_t kArrowUpDeg = 90u;
inline constexpr uint32_t kArrowDownDeg = 270u;

struct StageSpawn {
  float x;
  float z;
  float yaw;
  float dist;
};

struct PreviewOrbitConfig {
  float target_x;
  float target_y;
  float target_z;
  float radius;
  float eye_y;
  float start_angle_rad;
  float rad_per_tick;
  float fov_rad;
};

struct PreviewCameraPose {
  float eye[3];
  float target[3];
  float fov_rad;
  float roll_rad;
};

// Direction bitmasks in DOA4's per-slot pad held (0x830366E0) and rising-edge (0x830366E8) words:
// Up/Down: D-pad Up (0x1), D-pad Down (0x2), Left-Stick Up (0x10000), Left-Stick Down (0x20000).
// Left/Right: D-pad Left (0x4), D-pad Right (0x8), Left-Stick Left (0x40000), Left-Stick Right (0x80000).
inline constexpr uint32_t kUpDownEdgeMask = 0x00030003u;
inline constexpr uint32_t kLeftRightMask = 0x000C000Cu;
inline constexpr uint32_t kSelectExitNone = 0xFFFFFFFFu;

std::optional<uint8_t> ToggleStageTier(uint8_t stage_id);
std::optional<uint8_t> ParentUpperStage(uint8_t stage_id);
uint32_t NormalizeForStageList(uint32_t stage_id);
bool IsLowerTierStage(uint8_t stage_id);
bool HasAlternateTier(uint8_t stage_id);

SelectViewerRole ResolveViewerRole(bool select_locked, bool in_online, bool is_mode3, uint64_t local_xuid,
                                   uint64_t picker_xuid);
std::optional<TierBadge> BadgeForStage(uint8_t stage_id, SelectViewerRole role);
std::optional<ThumbnailArrowLayout> ComputeThumbnailArrows(uint8_t stage_id, SelectViewerRole role,
                                                           uint8_t visible_count, uint32_t visible_slot,
                                                           float stride_x, float scroll_x);
bool ShouldBlinkArrowsVisible(int32_t scene_blink_frame);

bool ShouldProcessTierToggle(bool select_locked, uint32_t scene_state, uint32_t prev_cursor, uint32_t cur_cursor,
                             uint32_t prev_exit, uint32_t cur_exit);
bool HasCleanUpDownToggle(uint32_t held_word, uint32_t edge_word);
bool StageTableHasEnabledParent(std::span<const uint8_t> table_bytes, uint8_t lower_stage_id);
bool ShouldKeepLowerTierOnSparringReset(uint8_t match_start_stage, uint8_t active_stage);

std::optional<StageSpawn> CustomLowerTierSpawn(uint8_t stage_id);
std::optional<int16_t> CustomLowerTierPreviewCamera(uint8_t stage_id);
bool ShouldKeepPreviewCameraActive(uint32_t scene_state, uint32_t exit_reason);
bool ShouldApplyLowerTierPreviewCamera(uint32_t stage_select_ttl, uint8_t camera_mode, uint8_t active_stage);
std::optional<PreviewOrbitConfig> CustomLowerTierPreviewOrbit(uint8_t stage_id);
std::optional<PreviewCameraPose> ComputeLowerTierPreviewPose(uint8_t stage_id, uint32_t tick);

}  // namespace doa4::stage_tiers
