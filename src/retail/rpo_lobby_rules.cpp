// Pure logic and 1280x720 virtual layout for DOA4's native lobby ready-up rules card.
#include "rpo_lobby_rules.h"

#include <algorithm>

namespace doa4::rpo::lobby_rules {

namespace {

constexpr uint8_t kMaxGameMode = 5u;
constexpr uint8_t kMaxBattleType = 1u;
constexpr uint8_t kMaxRoundsIdx = 2u;
constexpr uint8_t kMaxLifeGauge = 4u;
constexpr uint8_t kMaxTimeLimit = 5u;

constexpr float kPanelCx = 1044.0f;
constexpr float kPanelCy = 502.0f;
constexpr float kPanelW = 416.0f;
constexpr float kPanelH = 152.0f;

constexpr float kRow0Y = 456.0f;
constexpr float kRow1Y = 490.0f;
constexpr float kRow2Y = 522.0f;
constexpr float kRow3Y = 554.0f;

constexpr float kLabelX = 858.0f;
constexpr float kLabelMaxW = 180.0f;
constexpr float kLabelScale = 0.68f;

constexpr float kPipScale = 0.68f;
constexpr float kPipStepX = 28.0f;
constexpr float kLastPipCx = 1210.0f;  // 5 life pips: 1098..1210 (right edge ~1222 inside panel right 1252)

constexpr float kModeIconCx = 874.0f;
constexpr float kModeIconScale = 0.26f;  // 114x114 -> ~29.6x29.6
constexpr float kModeTextX = 896.0f;
constexpr float kModeTextMaxW = 152.0f;
constexpr float kModeTextScale = 0.70f;

constexpr float kBattleIconCx = 1068.0f;
constexpr float kBattleIconScale = 0.30f;  // 90x90 -> 27x27
constexpr float kBattleTextX = 1088.0f;
constexpr float kBattleTextMaxW = 144.0f;
constexpr float kBattleTextScale = 0.65f;

constexpr float kTimerIconCx = 1198.0f;  // 60x32 * 0.78 = 46.8x25 -> right edge ~1221.4
constexpr float kTimerIconScale = 0.78f;

}  // namespace

Rules DecodeRoomRules(std::span<const uint8_t> settings_block_38) {
  auto byte_at = [&](size_t idx) -> uint8_t {
    return idx < settings_block_38.size() ? settings_block_38[idx] : uint8_t{0};
  };

  Rules out;
  out.game_mode = std::min<uint8_t>(byte_at(0), kMaxGameMode);
  const bool force_single_rounds_zero = (out.game_mode == 2u || out.game_mode == 3u);

  const uint8_t raw_battle = force_single_rounds_zero ? uint8_t{0} : byte_at(1);
  const uint8_t raw_rounds = force_single_rounds_zero ? uint8_t{0} : static_cast<uint8_t>(byte_at(2) & 0x7Fu);

  out.battle_type = std::min<uint8_t>(raw_battle, kMaxBattleType);
  out.rounds_max = (!force_single_rounds_zero && out.battle_type == 1u) ? uint8_t{2} : uint8_t{3};

  const uint8_t rounds_idx = std::min<uint8_t>(raw_rounds, kMaxRoundsIdx);
  // sub_824D2810 looks up rounds_table[rounds_idx].count (1..3) and loops 0..rounds_max-1.
  out.rounds_filled = std::min<uint8_t>(static_cast<uint8_t>(rounds_idx + 1u), out.rounds_max);

  out.life_gauge = std::min<uint8_t>(byte_at(3), kMaxLifeGauge);
  out.time_limit = std::min<uint8_t>(byte_at(4), kMaxTimeLimit);
  return out;
}

bool ShouldDrawLobbyRules(bool online, bool in_room, bool lobby_active, bool dialog_open, bool room_menu_open,
                          bool settings_panel_open) {
  return online && in_room && lobby_active && !dialog_open && !room_menu_open && !settings_panel_open;
}

uint32_t ClampLanguageIndex(bool profile_loaded, uint8_t lang_byte) {
  if (!profile_loaded) return 0u;
  return lang_byte < kLangCount ? uint32_t{lang_byte} : kLangEnglish;
}

RulesCardLayout ComputeRulesCardLayout(const Rules& rules) {
  const uint8_t mode = std::min<uint8_t>(rules.game_mode, kMaxGameMode);
  const bool force_single = (mode == 2u || mode == 3u);
  const uint8_t battle = force_single ? uint8_t{0} : std::min<uint8_t>(rules.battle_type, kMaxBattleType);
  const uint8_t rounds_max = (!force_single && battle == 1u) ? uint8_t{2} : uint8_t{3};
  const uint8_t rounds_filled = std::clamp<uint8_t>(rules.rounds_filled, uint8_t{1}, rounds_max);
  const uint8_t life = std::min<uint8_t>(rules.life_gauge, kMaxLifeGauge);
  const uint8_t life_filled = static_cast<uint8_t>(life + 1u);
  const uint8_t time_idx = std::min<uint8_t>(rules.time_limit, kMaxTimeLimit);

  RulesCardLayout lay;
  lay.panel_cx = kPanelCx;
  lay.panel_cy = kPanelCy;
  lay.panel_w = kPanelW;
  lay.panel_h = kPanelH;
  lay.left = kPanelCx - kPanelW * 0.5f;
  lay.right = kPanelCx + kPanelW * 0.5f;
  lay.top = kPanelCy - kPanelH * 0.5f;
  lay.bottom = kPanelCy + kPanelH * 0.5f;

  lay.mode_icon = {kModeSpriteIds[mode], kModeIconCx, kRow0Y, kModeIconScale};
  lay.mode_text = {kModeTextX, kRow0Y, kModeTextMaxW, kModeTextScale, 0x10u};
  lay.mode_string_id = kModeStringIds[mode];

  lay.battle_icon = {kBattleSpriteIds[battle], kBattleIconCx, kRow0Y, kBattleIconScale};
  lay.battle_text = {kBattleTextX, kRow0Y, kBattleTextMaxW, kBattleTextScale, 0x10u};
  lay.battle_string_id = kBattleStringIds[battle];

  lay.rounds_label = {kLabelX, kRow1Y, kLabelMaxW, kLabelScale, 0x10u};
  lay.round_pip_count = rounds_max;
  const float round_start_cx = kLastPipCx - static_cast<float>(rounds_max - 1u) * kPipStepX;
  for (size_t i = 0; i < rounds_max; ++i) {
    const uint32_t sid = (i < rounds_filled) ? kRoundPipFilledSprite : kRoundPipEmptySprite;
    lay.round_pips[i] = {sid, round_start_cx + static_cast<float>(i) * kPipStepX, kRow1Y, kPipScale};
  }

  lay.life_label = {kLabelX, kRow2Y, kLabelMaxW, kLabelScale, 0x10u};
  const float life_start_cx = kLastPipCx - 4.0f * kPipStepX;
  for (size_t i = 0; i < lay.life_pips.size(); ++i) {
    const uint32_t sid = (i < life_filled) ? kLifePipFilledSprite : kLifePipEmptySprite;
    lay.life_pips[i] = {sid, life_start_cx + static_cast<float>(i) * kPipStepX, kRow2Y, kPipScale};
  }

  lay.time_label = {kLabelX, kRow3Y, kLabelMaxW, kLabelScale, 0x10u};
  lay.timer_icon = {kTimerSpriteIds[time_idx], kTimerIconCx, kRow3Y, kTimerIconScale};

  return lay;
}

}  // namespace doa4::rpo::lobby_rules
