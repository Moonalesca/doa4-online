// Alternate Stage Tier Starting Points & Story Stage Variants pure core module:
// lower-tier stage pairs, Story burning stage variants (DOATEC Great Hall & Tritower Heliport),
// Stage Select Up/Down cycling & normalization rules, Random Stage Story variant rolls,
// Shared Select viewer-role classification, native tier badge labels/layout, Sparring Reset
// preservation, and optional lower-tier spawn/camera override tables.
// Pure standard-library C++ (no rex/ or platform headers); covered by tests/host/stage_tiers_host_test.cpp.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>

namespace doa4::stage_tiers {

// Virtual stage IDs (< 0x33, unused in retail DOA4) representing Story-mode-only stage variants.
// Carried natively through Stage Select (DAT_8310b710), Random Stage (sub_825382A8), online room
// sync (DAT_833fc06e / DAT_833fdb32 / DAT_830bd964), and Fight Again, then resolved to their real
// parent stage ID (0x0D / 0x25) at preview & match load while activating the matching Story state.
inline constexpr uint8_t kStageGreatHallNormal = 0x0Du;
inline constexpr uint8_t kStageHeliportNormal = 0x25u;
inline constexpr uint8_t kStageGreatHallBurning = 0x2Au;     // DOATEC Great Hall (Story burning)
inline constexpr uint8_t kStageHeliportProgressive = 0x2Bu;  // Tritower Heliport (Story progressive burning)
inline constexpr uint8_t kStageHeliportInferno = 0x2Cu;      // Tritower Heliport (Story full inferno)

enum class StoryVariant : uint8_t {
  kNone = 0,
  kGreatHallBurning = 1,
  kHeliportProgressive = 2,
  kHeliportInferno = 3,
};

struct StorySpoofParams {
  uint8_t mode;  // DAT_83035CC0 (3 = Story)
  uint8_t bout;  // DAT_82FCCC43 (Story round index)
  uint8_t ch;    // DAT_830ACFCD (Story character ID)
};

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

struct StoryStageEntry {
  uint8_t virtual_id;
  uint8_t parent_id;
  StoryVariant variant;
  const char16_t* picker_label;
  const char16_t* opponent_label;
  const char16_t* spectator_label;
};

inline constexpr std::array<StoryStageEntry, 3> kStoryStageEntries = {{
    {kStageGreatHallBurning, kStageGreatHallNormal, StoryVariant::kGreatHallBurning, u"STORY: BURNING",
     u"STORY: BURNING", u"GREAT HALL - BURNING"},
    {kStageHeliportProgressive, kStageHeliportNormal, StoryVariant::kHeliportProgressive, u"STORY: BURNING",
     u"STORY: BURNING", u"HELIPORT - BURNING"},
    {kStageHeliportInferno, kStageHeliportNormal, StoryVariant::kHeliportInferno, u"STORY: INFERNO",
     u"STORY: INFERNO", u"HELIPORT - INFERNO"},
}};

enum class SelectViewerRole : uint8_t {
  kPicker = 0,          // offline picker, online Shared Select active picker, or online Mode-3 picker
  kSharedOpponent = 1,  // online Shared Select non-picking fighter (DAT_8310b720 == 0, XUID != picker)
  kSpectator = 2,       // online spectator or Mode-3 Host (DAT_8310b720 != 0, no stage banner)
};

struct TierBadge {
  const char16_t* text;
  bool highlighted;  // true on alternate/lower/story variant, false (subtle) on default picker hint
};

// 1280x720 virtual UI layout for the compact native DOA4 tier pill centered above the
// Stage Select banner sprite (0x82C78258 at x=443, y=472).
struct TierBadgeLayout {
  int16_t cx = 640;
  int16_t cy = 432;
  int16_t w = 276;
  int16_t h = 44;
  float text_scale = 0.64f;
};
inline constexpr TierBadgeLayout kTierBadgeLayout{};

// 1280x720 virtual UI layout for Up/Down cursor arrows drawn above and below the
// highlighted stage thumbnail on Stage Select when the stage has an alternate tier/variant.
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
// Up: D-pad Up (0x1), Left-Stick Up (0x10000).
// Down: D-pad Down (0x2), Left-Stick Down (0x20000).
// Left/Right: D-pad Left (0x4), D-pad Right (0x8), Left-Stick Left (0x40000), Left-Stick Right (0x80000).
inline constexpr uint32_t kUpEdgeMask = 0x00010001u;
inline constexpr uint32_t kDownEdgeMask = 0x00020002u;
inline constexpr uint32_t kUpDownEdgeMask = kUpEdgeMask | kDownEdgeMask;
inline constexpr uint32_t kLeftRightMask = 0x000C000Cu;
inline constexpr uint32_t kSelectExitNone = 0xFFFFFFFFu;
inline constexpr uint32_t kSelectExitCancel = 0x10u;
inline constexpr uint32_t kSelectExitConfirm = 0x20u;

std::optional<uint8_t> CycleStageVariant(uint8_t stage_id, int direction);
std::optional<uint8_t> ToggleStageTier(uint8_t stage_id);
std::optional<uint8_t> ParentUpperStage(uint8_t stage_id);
uint32_t NormalizeForStageList(uint32_t stage_id);
bool IsLowerTierStage(uint8_t stage_id);
bool IsStoryVariantStage(uint8_t stage_id);
bool IsAlternateStage(uint8_t stage_id);
bool HasAlternateTier(uint8_t stage_id);

uint8_t RealStageId(uint8_t stage_id);
StoryVariant StoryVariantForStage(uint8_t stage_id);
std::optional<StorySpoofParams> StorySpoofFor(StoryVariant variant, uint8_t active_real_stage);
bool HasRandomStoryVariants(uint8_t stage_id);
uint8_t RollStoryVariantOnRandom(uint8_t picked_stage, uint32_t rng_val);

SelectViewerRole ResolveViewerRole(bool select_locked, bool in_online, bool is_mode3, uint64_t local_xuid,
                                   uint64_t picker_xuid);
std::optional<TierBadge> BadgeForStage(uint8_t stage_id, SelectViewerRole role);
std::optional<ThumbnailArrowLayout> ComputeThumbnailArrows(uint8_t stage_id, SelectViewerRole role,
                                                           uint8_t visible_count, uint32_t visible_slot,
                                                           float stride_x, float scroll_x);
bool ShouldBlinkArrowsVisible(int32_t scene_blink_frame);

bool ShouldProcessTierToggle(bool select_locked, uint32_t scene_state, uint32_t prev_cursor, uint32_t cur_cursor,
                             uint32_t prev_exit, uint32_t cur_exit);
int CleanUpDownDirection(uint32_t held_word, uint32_t edge_word);
bool HasCleanUpDownToggle(uint32_t held_word, uint32_t edge_word);
bool StageTableHasEnabledParent(std::span<const uint8_t> table_bytes, uint8_t alt_stage_id);
bool ShouldKeepLowerTierOnSparringReset(uint8_t match_start_stage, uint8_t active_stage);

std::optional<StageSpawn> CustomLowerTierSpawn(uint8_t stage_id);
std::optional<int16_t> CustomLowerTierPreviewCamera(uint8_t stage_id);
bool ShouldKeepPreviewCameraActive(uint32_t scene_state, uint32_t exit_reason);
bool ShouldApplyLowerTierPreviewCamera(uint32_t stage_select_ttl, uint8_t camera_mode, uint8_t active_stage);
std::optional<PreviewOrbitConfig> CustomLowerTierPreviewOrbit(uint8_t stage_id);
std::optional<PreviewCameraPose> ComputeLowerTierPreviewPose(uint8_t stage_id, uint32_t tick);

}  // namespace doa4::stage_tiers
