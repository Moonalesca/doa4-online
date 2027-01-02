// Host unit tests for Alternate Stage Tier Starting Points pure core module (src/doa4_stage_tiers.h/.cpp).
// Pure standard-library C++ (no rex/ or Windows headers); runs on Windows and POSIX.

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

#include "../../src/doa4_stage_tiers.h"

namespace {

namespace st = doa4::stage_tiers;

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(expr) Check(static_cast<bool>(expr), #expr, __LINE__)

void PutBe32(std::vector<uint8_t>& buf, size_t at, uint32_t v) {
  buf[at + 0] = static_cast<uint8_t>((v >> 24) & 0xFFu);
  buf[at + 1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  buf[at + 2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  buf[at + 3] = static_cast<uint8_t>(v & 0xFFu);
}

void TestStageMappingExhaustive() {
  CHECK(st::kStageTierPairs.size() == 3u);
  CHECK(st::kStoryStageEntries.size() == 3u);

  for (uint32_t s = 0; s < 256u; ++s) {
    const uint8_t id = static_cast<uint8_t>(s);
    if (id == 0x0Eu) {
      CHECK(st::ToggleStageTier(id) == 0x16u);
      CHECK(st::CycleStageVariant(id, 1) == 0x16u);
      CHECK(st::CycleStageVariant(id, -1) == 0x16u);
      CHECK(!st::ParentUpperStage(id).has_value());
      CHECK(!st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(!st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == id);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == 0x0Eu);
    } else if (id == 0x16u) {
      CHECK(st::ToggleStageTier(id) == 0x0Eu);
      CHECK(st::CycleStageVariant(id, 1) == 0x0Eu);
      CHECK(st::CycleStageVariant(id, -1) == 0x0Eu);
      CHECK(st::ParentUpperStage(id) == 0x0Eu);
      CHECK(st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == id);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == 0x0Eu);
    } else if (id == 0x0Fu) {
      CHECK(st::ToggleStageTier(id) == 0x1Du);
      CHECK(st::CycleStageVariant(id, 1) == 0x1Du);
      CHECK(st::CycleStageVariant(id, -1) == 0x1Du);
      CHECK(!st::ParentUpperStage(id).has_value());
      CHECK(!st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(!st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == id);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == 0x0Fu);
    } else if (id == 0x1Du) {
      CHECK(st::ToggleStageTier(id) == 0x0Fu);
      CHECK(st::CycleStageVariant(id, 1) == 0x0Fu);
      CHECK(st::CycleStageVariant(id, -1) == 0x0Fu);
      CHECK(st::ParentUpperStage(id) == 0x0Fu);
      CHECK(st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == id);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == 0x0Fu);
    } else if (id == 0x10u) {
      CHECK(st::ToggleStageTier(id) == 0x1Eu);
      CHECK(st::CycleStageVariant(id, 1) == 0x1Eu);
      CHECK(st::CycleStageVariant(id, -1) == 0x1Eu);
      CHECK(!st::ParentUpperStage(id).has_value());
      CHECK(!st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(!st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == id);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == 0x10u);
    } else if (id == 0x1Eu) {
      CHECK(st::ToggleStageTier(id) == 0x10u);
      CHECK(st::CycleStageVariant(id, 1) == 0x10u);
      CHECK(st::CycleStageVariant(id, -1) == 0x10u);
      CHECK(st::ParentUpperStage(id) == 0x10u);
      CHECK(st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == id);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == 0x10u);
    } else if (id == st::kStageGreatHallNormal) {
      CHECK(st::ToggleStageTier(id) == st::kStageGreatHallBurning);
      CHECK(st::CycleStageVariant(id, 1) == st::kStageGreatHallBurning);
      CHECK(st::CycleStageVariant(id, -1) == st::kStageGreatHallBurning);
      CHECK(!st::ParentUpperStage(id).has_value());
      CHECK(!st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(!st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == st::kStageGreatHallNormal);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == st::kStageGreatHallNormal);
    } else if (id == st::kStageGreatHallBurning) {
      CHECK(st::ToggleStageTier(id) == st::kStageGreatHallNormal);
      CHECK(st::CycleStageVariant(id, 1) == st::kStageGreatHallNormal);
      CHECK(st::CycleStageVariant(id, -1) == st::kStageGreatHallNormal);
      CHECK(st::ParentUpperStage(id) == st::kStageGreatHallNormal);
      CHECK(!st::IsLowerTierStage(id));
      CHECK(st::IsStoryVariantStage(id));
      CHECK(st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == st::kStageGreatHallNormal);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kGreatHallBurning);
      CHECK(st::NormalizeForStageList(s) == st::kStageGreatHallNormal);
    } else if (id == st::kStageHeliportNormal) {
      CHECK(st::ToggleStageTier(id) == st::kStageHeliportProgressive);
      CHECK(st::CycleStageVariant(id, 1) == st::kStageHeliportProgressive);
      CHECK(st::CycleStageVariant(id, -1) == st::kStageHeliportInferno);
      CHECK(!st::ParentUpperStage(id).has_value());
      CHECK(!st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(!st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == st::kStageHeliportNormal);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == st::kStageHeliportNormal);
    } else if (id == st::kStageHeliportProgressive) {
      CHECK(st::ToggleStageTier(id) == st::kStageHeliportInferno);
      CHECK(st::CycleStageVariant(id, 1) == st::kStageHeliportInferno);
      CHECK(st::CycleStageVariant(id, -1) == st::kStageHeliportNormal);
      CHECK(st::ParentUpperStage(id) == st::kStageHeliportNormal);
      CHECK(!st::IsLowerTierStage(id));
      CHECK(st::IsStoryVariantStage(id));
      CHECK(st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == st::kStageHeliportNormal);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kHeliportProgressive);
      CHECK(st::NormalizeForStageList(s) == st::kStageHeliportNormal);
    } else if (id == st::kStageHeliportInferno) {
      CHECK(st::ToggleStageTier(id) == st::kStageHeliportNormal);
      CHECK(st::CycleStageVariant(id, 1) == st::kStageHeliportNormal);
      CHECK(st::CycleStageVariant(id, -1) == st::kStageHeliportProgressive);
      CHECK(st::ParentUpperStage(id) == st::kStageHeliportNormal);
      CHECK(!st::IsLowerTierStage(id));
      CHECK(st::IsStoryVariantStage(id));
      CHECK(st::IsAlternateStage(id));
      CHECK(st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == st::kStageHeliportNormal);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kHeliportInferno);
      CHECK(st::NormalizeForStageList(s) == st::kStageHeliportNormal);
    } else {
      CHECK(!st::ToggleStageTier(id).has_value());
      CHECK(!st::CycleStageVariant(id, 1).has_value());
      CHECK(!st::CycleStageVariant(id, -1).has_value());
      CHECK(!st::ParentUpperStage(id).has_value());
      CHECK(!st::IsLowerTierStage(id));
      CHECK(!st::IsStoryVariantStage(id));
      CHECK(!st::IsAlternateStage(id));
      CHECK(!st::HasAlternateTier(id));
      CHECK(st::RealStageId(id) == id);
      CHECK(st::StoryVariantForStage(id) == st::StoryVariant::kNone);
      CHECK(st::NormalizeForStageList(s) == s);
    }
    CHECK(!st::CycleStageVariant(id, 0).has_value());
  }

  // Sentinels & >0xFF values must pass through untouched (Review Focus #1).
  CHECK(st::NormalizeForStageList(0xFFFFFFFFu) == 0xFFFFFFFFu);
  CHECK(st::NormalizeForStageList(0x000000FFu) == 0x000000FFu);
  CHECK(st::NormalizeForStageList(0x00000116u) == 0x00000116u);
  CHECK(st::NormalizeForStageList(0x80000016u) == 0x80000016u);
  CHECK(st::NormalizeForStageList(0x0000012Au) == 0x0000012Au);
}

void TestStorySpoofAndRandomRoll() {
  // Story spoof parameters only activate on the matching real stage.
  const auto tc = st::StorySpoofFor(st::StoryVariant::kGreatHallBurning, st::kStageGreatHallNormal);
  CHECK(tc.has_value() && tc->mode == 3u && tc->bout == 7u && tc->ch == 0x07u);
  CHECK(!st::StorySpoofFor(st::StoryVariant::kGreatHallBurning, st::kStageHeliportNormal).has_value());

  const auto hel_p = st::StorySpoofFor(st::StoryVariant::kHeliportProgressive, st::kStageHeliportNormal);
  CHECK(hel_p.has_value() && hel_p->mode == 3u && hel_p->bout == 6u && hel_p->ch == 0x07u);
  CHECK(!st::StorySpoofFor(st::StoryVariant::kHeliportProgressive, st::kStageGreatHallNormal).has_value());

  const auto hel_i = st::StorySpoofFor(st::StoryVariant::kHeliportInferno, st::kStageHeliportNormal);
  CHECK(hel_i.has_value() && hel_i->mode == 3u && hel_i->bout == 6u && hel_i->ch == 0x00u);
  CHECK(!st::StorySpoofFor(st::StoryVariant::kHeliportInferno, st::kStageGreatHallNormal).has_value());

  CHECK(!st::StorySpoofFor(st::StoryVariant::kNone, st::kStageGreatHallNormal).has_value());
  CHECK(!st::StorySpoofFor(st::StoryVariant::kNone, st::kStageHeliportNormal).has_value());

  // Random stage Story variant roll: only 0x0D and 0x25 participate; lower tiers stay out of Random.
  for (uint32_t s = 0; s < 256u; ++s) {
    const uint8_t id = static_cast<uint8_t>(s);
    if (id == st::kStageGreatHallNormal) {
      CHECK(st::HasRandomStoryVariants(id));
      CHECK(st::RollStoryVariantOnRandom(id, 0u) == st::kStageGreatHallNormal);
      CHECK(st::RollStoryVariantOnRandom(id, 1u) == st::kStageGreatHallBurning);
      CHECK(st::RollStoryVariantOnRandom(id, 2u) == st::kStageGreatHallNormal);
      CHECK(st::RollStoryVariantOnRandom(id, 3u) == st::kStageGreatHallBurning);
    } else if (id == st::kStageHeliportNormal) {
      CHECK(st::HasRandomStoryVariants(id));
      CHECK(st::RollStoryVariantOnRandom(id, 0u) == st::kStageHeliportNormal);
      CHECK(st::RollStoryVariantOnRandom(id, 1u) == st::kStageHeliportInferno);
      CHECK(st::RollStoryVariantOnRandom(id, 2u) == st::kStageHeliportNormal);
      CHECK(st::RollStoryVariantOnRandom(id, 3u) == st::kStageHeliportInferno);
    } else {
      CHECK(!st::HasRandomStoryVariants(id));
      for (uint32_t r = 0; r < 6u; ++r) {
        CHECK(st::RollStoryVariantOnRandom(id, r) == id);
      }
    }
  }
}

void TestViewerRoleAndBadges() {
  // Viewer role classification (Review Focus #5).
  CHECK(st::ResolveViewerRole(true, true, false, 100u, 100u) == st::SelectViewerRole::kSpectator);
  CHECK(st::ResolveViewerRole(true, true, true, 100u, 100u) == st::SelectViewerRole::kSpectator);
  CHECK(st::ResolveViewerRole(true, false, false, 0u, 0u) == st::SelectViewerRole::kSpectator);

  CHECK(st::ResolveViewerRole(false, false, false, 0u, 0u) == st::SelectViewerRole::kPicker);
  CHECK(st::ResolveViewerRole(false, true, true, 100u, 200u) == st::SelectViewerRole::kPicker);

  CHECK(st::ResolveViewerRole(false, true, false, 0x1111u, 0x1111u) == st::SelectViewerRole::kPicker);
  CHECK(st::ResolveViewerRole(false, true, false, 0x1111u, 0x2222u) == st::SelectViewerRole::kSharedOpponent);
  CHECK(st::ResolveViewerRole(false, true, false, 0u, 0u) == st::SelectViewerRole::kSharedOpponent);
  CHECK(st::ResolveViewerRole(false, true, false, 0x1111u, 0u) == st::SelectViewerRole::kSharedOpponent);
  CHECK(st::ResolveViewerRole(false, true, false, 0u, 0x1111u) == st::SelectViewerRole::kSharedOpponent);

  // Badge lookup across all 256 IDs x 3 roles.
  for (uint32_t s = 0; s < 256u; ++s) {
    const uint8_t id = static_cast<uint8_t>(s);
    const auto b_pick = st::BadgeForStage(id, st::SelectViewerRole::kPicker);
    const auto b_opp = st::BadgeForStage(id, st::SelectViewerRole::kSharedOpponent);
    const auto b_spec = st::BadgeForStage(id, st::SelectViewerRole::kSpectator);

    if (id == 0x0Eu || id == 0x0Fu || id == 0x10u || id == st::kStageGreatHallNormal ||
        id == st::kStageHeliportNormal) {
      CHECK(b_pick.has_value());
      CHECK(!b_pick->highlighted);
      CHECK(b_pick->text != nullptr && std::u16string_view(b_pick->text).find(u"UP/DOWN") == std::u16string_view::npos);
      CHECK(!b_opp.has_value());
      CHECK(!b_spec.has_value());
    } else if (st::IsAlternateStage(id)) {
      CHECK(b_pick.has_value());
      CHECK(b_pick->highlighted);
      CHECK(b_pick->text != nullptr && std::u16string_view(b_pick->text).find(u"UP/DOWN") == std::u16string_view::npos);

      CHECK(b_opp.has_value());
      CHECK(b_opp->highlighted);
      CHECK(b_opp->text != nullptr && std::u16string_view(b_opp->text).find(u"UP/DOWN") == std::u16string_view::npos);

      CHECK(b_spec.has_value());
      CHECK(b_spec->highlighted);
      CHECK(b_spec->text != nullptr && std::u16string_view(b_spec->text).find(u"UP/DOWN") == std::u16string_view::npos);
      CHECK(std::u16string_view(b_spec->text) != std::u16string_view(b_opp->text));
    } else {
      CHECK(!b_pick.has_value());
      CHECK(!b_opp.has_value());
      CHECK(!b_spec.has_value());
    }
  }

  // Exact upper, lower, and Story variant labels.
  CHECK(std::u16string_view(st::BadgeForStage(0x0Eu, st::SelectViewerRole::kPicker)->text) == u"UPPER: MARKET");
  CHECK(std::u16string_view(st::BadgeForStage(0x16u, st::SelectViewerRole::kPicker)->text) == u"LOWER: BEACH");
  CHECK(std::u16string_view(st::BadgeForStage(0x0Fu, st::SelectViewerRole::kPicker)->text) == u"UPPER: HIDEOUT");
  CHECK(std::u16string_view(st::BadgeForStage(0x1Du, st::SelectViewerRole::kPicker)->text) == u"LOWER: CAVERN");
  CHECK(std::u16string_view(st::BadgeForStage(0x10u, st::SelectViewerRole::kPicker)->text) == u"UPPER: TEMPLE");
  CHECK(std::u16string_view(st::BadgeForStage(0x1Eu, st::SelectViewerRole::kPicker)->text) == u"LOWER: BASEMENT");
  CHECK(std::u16string_view(st::BadgeForStage(0x16u, st::SelectViewerRole::kSharedOpponent)->text) == u"LOWER: BEACH");
  CHECK(std::u16string_view(st::BadgeForStage(0x1Du, st::SelectViewerRole::kSharedOpponent)->text) == u"LOWER: CAVERN");
  CHECK(std::u16string_view(st::BadgeForStage(0x1Eu, st::SelectViewerRole::kSharedOpponent)->text) == u"LOWER: BASEMENT");

  CHECK(std::u16string_view(st::BadgeForStage(0x0Du, st::SelectViewerRole::kPicker)->text) == u"NORMAL: HALL");
  CHECK(std::u16string_view(st::BadgeForStage(0x2Au, st::SelectViewerRole::kPicker)->text) == u"STORY: BURNING");
  CHECK(std::u16string_view(st::BadgeForStage(0x2Au, st::SelectViewerRole::kSpectator)->text) ==
        u"GREAT HALL - BURNING");
  CHECK(std::u16string_view(st::BadgeForStage(0x25u, st::SelectViewerRole::kPicker)->text) == u"NORMAL: HELIPORT");
  CHECK(std::u16string_view(st::BadgeForStage(0x2Bu, st::SelectViewerRole::kPicker)->text) == u"STORY: BURNING");
  CHECK(std::u16string_view(st::BadgeForStage(0x2Bu, st::SelectViewerRole::kSpectator)->text) ==
        u"HELIPORT - BURNING");
  CHECK(std::u16string_view(st::BadgeForStage(0x2Cu, st::SelectViewerRole::kPicker)->text) == u"STORY: INFERNO");
  CHECK(std::u16string_view(st::BadgeForStage(0x2Cu, st::SelectViewerRole::kSpectator)->text) ==
        u"HELIPORT - INFERNO");
}

void TestStageTableParentGate() {
  // Synthetic 17 x 16B big-endian stage table mirroring 0x82C32AF8 (Review Focus #2).
  std::vector<uint8_t> table(17u * 16u, 0u);
  auto set_entry = [&](size_t idx, uint8_t stage_id, uint32_t status) {
    table[idx * 16u] = stage_id;
    PutBe32(table, idx * 16u + 12u, status);
  };
  set_entry(0, 0x25u, 3u);   // Tritower Heliport enabled
  set_entry(5, 0x0Eu, 3u);   // Seaside Market enabled
  set_entry(6, 0x0Fu, 0u);   // Ninja Hideout hidden (e.g. offline Tag without tweak)
  set_entry(10, 0x0Du, 0u);  // DOATEC Great Hall hidden
  set_entry(11, 0x10u, 1u);  // Temple locked
  set_entry(12, 0xFFu, 3u);  // Random

  CHECK(st::StageTableHasEnabledParent(table, 0x16u));
  CHECK(!st::StageTableHasEnabledParent(table, 0x1Du));
  CHECK(!st::StageTableHasEnabledParent(table, 0x1Eu));
  CHECK(!st::StageTableHasEnabledParent(table, 0x2Au));
  CHECK(st::StageTableHasEnabledParent(table, 0x2Bu));
  CHECK(st::StageTableHasEnabledParent(table, 0x2Cu));

  // Enable Ninja Hideout, DOATEC Great Hall & Temple -> all pass.
  set_entry(6, 0x0Fu, 3u);
  set_entry(10, 0x0Du, 3u);
  set_entry(11, 0x10u, 3u);
  CHECK(st::StageTableHasEnabledParent(table, 0x1Du));
  CHECK(st::StageTableHasEnabledParent(table, 0x1Eu));
  CHECK(st::StageTableHasEnabledParent(table, 0x2Au));

  // Non-lower stages rejected.
  CHECK(!st::StageTableHasEnabledParent(table, 0x0Eu));
  CHECK(!st::StageTableHasEnabledParent(table, 0xFFu));
  CHECK(!st::StageTableHasEnabledParent(table, 0x14u));

  // Truncated / empty tables rejected.
  std::vector<uint8_t> tiny(12u, 0u);
  CHECK(!st::StageTableHasEnabledParent(tiny, 0x16u));
  CHECK(!st::StageTableHasEnabledParent({}, 0x16u));
}

void TestToggleInputGuard() {
  // Review Focus #4: diagonal stick / confirm / cancel / locked / exiting states.
  CHECK(st::kUpDownEdgeMask == (0x1u | 0x2u | 0x10000u | 0x20000u));
  CHECK(st::kLeftRightMask == (0x4u | 0x8u | 0x40000u | 0x80000u));
  CHECK(st::ShouldProcessTierToggle(false, 0u, 5u, 5u, 0xFFFFFFFFu, 0xFFFFFFFFu));
  CHECK(st::ShouldProcessTierToggle(false, 1u, 5u, 5u, 0xFFFFFFFFu, 0xFFFFFFFFu));

  CHECK(!st::ShouldProcessTierToggle(true, 1u, 5u, 5u, 0xFFFFFFFFu, 0xFFFFFFFFu));   // select locked
  CHECK(!st::ShouldProcessTierToggle(false, 2u, 5u, 5u, 0xFFFFFFFFu, 0xFFFFFFFFu));  // exiting state 2
  CHECK(!st::ShouldProcessTierToggle(false, 3u, 5u, 5u, 0xFFFFFFFFu, 0xFFFFFFFFu));  // exiting state 3
  CHECK(!st::ShouldProcessTierToggle(false, 1u, 5u, 6u, 0xFFFFFFFFu, 0xFFFFFFFFu));  // cursor moved L/R
  CHECK(!st::ShouldProcessTierToggle(false, 1u, 5u, 5u, 0xFFFFFFFFu, 0x20u));        // confirm
  CHECK(!st::ShouldProcessTierToggle(false, 1u, 5u, 5u, 0xFFFFFFFFu, 0x10u));        // cancel

  // Clean Up/Down edge detection rejects simultaneous held or rising Left/Right (diagonal drift).
  CHECK(st::CleanUpDownDirection(0u, 0x1u) == -1);
  CHECK(st::CleanUpDownDirection(0u, 0x2u) == 1);
  CHECK(st::CleanUpDownDirection(0u, 0x10000u) == -1);
  CHECK(st::CleanUpDownDirection(0u, 0x20000u) == 1);
  CHECK(st::CleanUpDownDirection(0x10000u, 0x10000u) == -1);
  CHECK(st::CleanUpDownDirection(0u, 0u) == 0);
  CHECK(st::CleanUpDownDirection(0x4u, 0x1u) == 0);
  CHECK(st::HasCleanUpDownToggle(0u, 0x1u));
  CHECK(st::HasCleanUpDownToggle(0u, 0x2u));
  CHECK(st::HasCleanUpDownToggle(0u, 0x10000u));
  CHECK(st::HasCleanUpDownToggle(0u, 0x20000u));
  CHECK(st::HasCleanUpDownToggle(0x10000u, 0x10000u));  // holding Up on the Up edge frame is clean
  CHECK(!st::HasCleanUpDownToggle(0u, 0u));
  CHECK(!st::HasCleanUpDownToggle(0u, 0x4u));
  CHECK(!st::HasCleanUpDownToggle(0u, 0x40000u));
  // Left/Right held between carousel repeat ticks must block Up/Down drift toggles.
  for (uint32_t lr : {0x4u, 0x8u, 0x40000u, 0x80000u}) {
    for (uint32_t ud : {0x1u, 0x2u, 0x10000u, 0x20000u}) {
      CHECK(!st::HasCleanUpDownToggle(lr, ud));
      CHECK(!st::HasCleanUpDownToggle(lr | ud, ud));
      CHECK(!st::HasCleanUpDownToggle(0u, lr | ud));
    }
  }
}

void TestSparringResetPolicy() {
  // Review Focus #3: lower-tier start stays on lower tier; retail upper->drop still resets to upper.
  CHECK(st::ShouldKeepLowerTierOnSparringReset(0x16u, 0x16u));
  CHECK(st::ShouldKeepLowerTierOnSparringReset(0x1Du, 0x1Du));
  CHECK(st::ShouldKeepLowerTierOnSparringReset(0x1Eu, 0x1Eu));

  CHECK(!st::ShouldKeepLowerTierOnSparringReset(0x0Eu, 0x16u));
  CHECK(!st::ShouldKeepLowerTierOnSparringReset(0x0Fu, 0x1Du));
  CHECK(!st::ShouldKeepLowerTierOnSparringReset(0x10u, 0x1Eu));
  CHECK(!st::ShouldKeepLowerTierOnSparringReset(0x16u, 0x1Du));
  CHECK(!st::ShouldKeepLowerTierOnSparringReset(0x0Eu, 0x0Eu));
  CHECK(!st::ShouldKeepLowerTierOnSparringReset(0x14u, 0x14u));
  CHECK(!st::ShouldKeepLowerTierOnSparringReset(0xFFu, 0x16u));
}

void TestBadgeLayoutGeometry() {
  constexpr float kBorder = 12.0f;
  constexpr float kGlyphBaseH = 32.0f;
  const auto& l = st::kTierBadgeLayout;

  const float left = static_cast<float>(l.cx) - static_cast<float>(l.w) * 0.5f;
  const float right = static_cast<float>(l.cx) + static_cast<float>(l.w) * 0.5f;
  const float top = static_cast<float>(l.cy) - static_cast<float>(l.h) * 0.5f;
  const float bottom = static_cast<float>(l.cy) + static_cast<float>(l.h) * 0.5f;

  CHECK(left >= 40.0f && right <= 1240.0f);
  CHECK(top >= 40.0f);
  // Clears native Stage Select banner sprite at y = 472 by >= 10 px.
  CHECK(bottom <= 462.0f);
  // Text height fits cleanly inside the 12 px top/bottom 9-slice border.
  const float inner_h = static_cast<float>(l.h) - 2.0f * kBorder;
  CHECK(l.text_scale > 0.4f && l.text_scale <= 0.8f);
  CHECK(kGlyphBaseH * l.text_scale <= inner_h + 1.0f);
}

void TestDefaultOverrideTables() {
  CHECK(!st::CustomLowerTierSpawn(0x0Eu).has_value());
  CHECK(!st::CustomLowerTierSpawn(0x14u).has_value());
  CHECK(!st::CustomLowerTierSpawn(0xFFu).has_value());

  CHECK(!st::CustomLowerTierPreviewCamera(0x0Eu).has_value());
  CHECK(!st::CustomLowerTierPreviewCamera(0x14u).has_value());
  CHECK(!st::CustomLowerTierPreviewCamera(0xFFu).has_value());

  for (uint8_t lower : {uint8_t{0x16}, uint8_t{0x1D}, uint8_t{0x1E}}) {
    if (const auto sp = st::CustomLowerTierSpawn(lower)) {
      CHECK(sp->dist > 0.5f && sp->dist < 10.0f);
    }
    if (const auto cam = st::CustomLowerTierPreviewCamera(lower)) {
      CHECK(*cam >= 0);
    }
  }
}

void TestPreviewCameraOrbit() {
  // Preview camera stays active throughout Stage Select's live 3D preview lifecycle:
  //   state 0 (opening) / state 1 (active): no exit reason (0xFFFFFFFF)
  //   state 2 (confirm 30-frame fade-out): exit 0x20 (confirm) or 0xFFFFFFFF (sub-page transition)
  //   state 3 (cancel 30-frame fade-out): exit 0xFFFFFFFF (offline B-cancel) or 0x10 (online abort/cancel)
  // Stage Select exit callbacks (sub_825381A0 / sub_82538178) and match load clear g_preview_ttl once fade completes.
  CHECK(st::ShouldKeepPreviewCameraActive(0u, st::kSelectExitNone));
  CHECK(st::ShouldKeepPreviewCameraActive(1u, st::kSelectExitNone));
  CHECK(st::ShouldKeepPreviewCameraActive(2u, st::kSelectExitConfirm));  // confirm fade-out keeps custom preview cam
  CHECK(st::ShouldKeepPreviewCameraActive(2u, st::kSelectExitNone));     // page transition fade-out
  CHECK(st::ShouldKeepPreviewCameraActive(3u, st::kSelectExitNone));     // offline B-cancel fade-out
  CHECK(st::ShouldKeepPreviewCameraActive(3u, st::kSelectExitCancel));   // online abort/cancel fade-out

  CHECK(!st::ShouldKeepPreviewCameraActive(4u, st::kSelectExitNone));    // out-of-range menu phase
  CHECK(!st::ShouldKeepPreviewCameraActive(1u, st::kSelectExitConfirm)); // mismatched state/exit
  CHECK(!st::ShouldKeepPreviewCameraActive(1u, st::kSelectExitCancel));  // mismatched state/exit
  CHECK(!st::ShouldKeepPreviewCameraActive(2u, st::kSelectExitCancel));  // mismatched state/exit
  CHECK(!st::ShouldKeepPreviewCameraActive(3u, st::kSelectExitConfirm)); // mismatched state/exit
  CHECK(!st::ShouldKeepPreviewCameraActive(1u, 0u));                     // non-active exit sentinel
  CHECK(!st::ShouldKeepPreviewCameraActive(2u, 0u));                     // invalid exit sentinel during confirm
  CHECK(!st::ShouldKeepPreviewCameraActive(3u, 0u));                     // invalid exit sentinel during cancel

  // Only active Stage Select (ttl > 0) in camera preview mode (2) on the 3 lower tiers gets the override.
  CHECK(st::ShouldApplyLowerTierPreviewCamera(1u, 2u, 0x16u));
  CHECK(st::ShouldApplyLowerTierPreviewCamera(8u, 2u, 0x1Du));
  CHECK(st::ShouldApplyLowerTierPreviewCamera(8u, 2u, 0x1Eu));

  CHECK(!st::ShouldApplyLowerTierPreviewCamera(0u, 2u, 0x16u));   // not in Stage Select
  CHECK(!st::ShouldApplyLowerTierPreviewCamera(8u, 0u, 0x16u));   // fight camera mode
  CHECK(!st::ShouldApplyLowerTierPreviewCamera(8u, 4u, 0x16u));   // non-preview camera mode
  CHECK(!st::ShouldApplyLowerTierPreviewCamera(8u, 2u, 0x0Eu));   // upper stage uses native cam
  CHECK(!st::ShouldApplyLowerTierPreviewCamera(8u, 2u, 0x0Fu));
  CHECK(!st::ShouldApplyLowerTierPreviewCamera(8u, 2u, 0x10u));
  CHECK(!st::ShouldApplyLowerTierPreviewCamera(8u, 2u, 0xFFu));

  for (uint32_t s = 0; s < 256u; ++s) {
    const uint8_t id = static_cast<uint8_t>(s);
    const auto orb = st::CustomLowerTierPreviewOrbit(id);
    const auto p0 = st::ComputeLowerTierPreviewPose(id, 0u);
    if (st::IsLowerTierStage(id)) {
      CHECK(orb.has_value());
      CHECK(p0.has_value());
      CHECK(orb->radius > 1.0f && orb->radius < 20.0f);
      CHECK(orb->fov_rad > 0.3f && orb->fov_rad < 1.4f);
      CHECK(orb->rad_per_tick > 0.0f && orb->rad_per_tick < 0.05f);

      const auto p1 = st::ComputeLowerTierPreviewPose(id, 120u);
      const auto p1_repeat = st::ComputeLowerTierPreviewPose(id, 120u);
      CHECK(p1.has_value() && p1_repeat.has_value());
      for (int i = 0; i < 3; ++i) {
        CHECK(std::isfinite(p0->eye[i]) && std::isfinite(p0->target[i]));
        CHECK(std::isfinite(p1->eye[i]) && std::isfinite(p1->target[i]));
        // Exact determinism for online lockstep.
        CHECK(p1->eye[i] == p1_repeat->eye[i]);
        CHECK(p1->target[i] == p1_repeat->target[i]);
      }
      CHECK(p0->roll_rad == 0.0f && p1->roll_rad == 0.0f);
      CHECK(p0->fov_rad == orb->fov_rad);
      const float dx0 = p0->eye[0] - p0->target[0];
      const float dz0 = p0->eye[2] - p0->target[2];
      const float r0 = std::hypot(dx0, dz0);
      CHECK(std::fabs(r0 - orb->radius) < 1e-3f);
      // Orbit advances smoothly over ticks.
      CHECK(std::hypot(p1->eye[0] - p0->eye[0], p1->eye[2] - p0->eye[2]) > 0.1f);
    } else {
      CHECK(!orb.has_value());
      CHECK(!p0.has_value());
    }
  }
}

void TestThumbnailArrows() {
  // Arrows show ONLY for the active picker on the 3 multi-tier pairs (upper or lower); disappear on 1-level stages.
  for (uint32_t s = 0; s < 256u; ++s) {
    const uint8_t id = static_cast<uint8_t>(s);
    const auto a_pick = st::ComputeThumbnailArrows(id, st::SelectViewerRole::kPicker, 5u, 2u, 200.0f, 0.0f);
    const auto a_opp = st::ComputeThumbnailArrows(id, st::SelectViewerRole::kSharedOpponent, 5u, 2u, 200.0f, 0.0f);
    const auto a_spec = st::ComputeThumbnailArrows(id, st::SelectViewerRole::kSpectator, 5u, 2u, 200.0f, 0.0f);
    CHECK(!a_opp.has_value());
    CHECK(!a_spec.has_value());
    if (st::HasAlternateTier(id)) {
      CHECK(a_pick.has_value());
    } else {
      CHECK(!a_pick.has_value());
    }
  }

  // Tatami (0x0A) and Random (0xFF) explicitly have no Up/Down arrows.
  CHECK(!st::ComputeThumbnailArrows(0x0Au, st::SelectViewerRole::kPicker, 5u, 1u, 200.0f, 0.0f).has_value());
  CHECK(!st::ComputeThumbnailArrows(0xFFu, st::SelectViewerRole::kPicker, 5u, 2u, 200.0f, 0.0f).has_value());

  // Exact carousel slot centers for 5 visible thumbnails with 200 px stride.
  const float expected_cx[5] = {240.0f, 440.0f, 640.0f, 840.0f, 1040.0f};
  for (uint32_t slot = 0; slot < 5u; ++slot) {
    const auto a = st::ComputeThumbnailArrows(0x0Eu, st::SelectViewerRole::kPicker, 5u, slot, 200.0f, 0.0f);
    CHECK(a.has_value());
    CHECK(std::fabs(a->cx - expected_cx[slot]) < 0.01f);
    // Above thumbnail top (507) and clearing banner (493); below thumbnail bottom (610) and clearing footer (640).
    CHECK(a->up_y >= 496.0f && a->up_y <= 503.0f);
    CHECK(a->down_y >= 616.0f && a->down_y <= 626.0f);
    CHECK(a->sprite_scale >= 0.25f && a->sprite_scale <= 0.60f);
    const float rot_half_h = (st::kArrowSpriteW * a->sprite_scale) * 0.5f;
    CHECK(a->up_y + rot_half_h <= 507.0f);
    CHECK(a->down_y - rot_half_h >= 610.0f);
    CHECK(a->down_y + rot_half_h <= 638.0f);
  }

  // Smooth carousel scroll offset shifts cx directly.
  const auto scrolled = st::ComputeThumbnailArrows(0x16u, st::SelectViewerRole::kPicker, 5u, 1u, 200.0f, 35.0f);
  CHECK(scrolled.has_value() && std::fabs(scrolled->cx - 475.0f) < 0.01f);

  // Invalid geometry rejected safely.
  CHECK(!st::ComputeThumbnailArrows(0x0Eu, st::SelectViewerRole::kPicker, 0u, 0u, 200.0f, 0.0f).has_value());
  CHECK(!st::ComputeThumbnailArrows(0x0Eu, st::SelectViewerRole::kPicker, 9u, 0u, 200.0f, 0.0f).has_value());
  CHECK(!st::ComputeThumbnailArrows(0x0Eu, st::SelectViewerRole::kPicker, 5u, 7u, 200.0f, 0.0f).has_value());
  CHECK(!st::ComputeThumbnailArrows(0x0Eu, st::SelectViewerRole::kPicker, 5u, 0u, 0.0f, 0.0f).has_value());
  CHECK(!st::ComputeThumbnailArrows(0x0Eu, st::SelectViewerRole::kPicker, 5u, 0u, -200.0f, 0.0f).has_value());
  CHECK(!st::ComputeThumbnailArrows(0x0Eu, st::SelectViewerRole::kPicker, 5u, 0u, 200.0f, -900.0f).has_value());

  // Blink phase matches native Stage Select Left/Right arrows (sub_82538600: frame % 40 < 20).
  for (int32_t f = 0; f < 120; ++f) {
    CHECK(st::ShouldBlinkArrowsVisible(f) == ((f % 40) < 20));
  }
  CHECK(st::ShouldBlinkArrowsVisible(1000));
  CHECK(!st::ShouldBlinkArrowsVisible(1020));
  CHECK(st::ShouldBlinkArrowsVisible(-1));
}

}  // namespace

int main() {
  TestStageMappingExhaustive();
  TestStorySpoofAndRandomRoll();
  TestViewerRoleAndBadges();
  TestStageTableParentGate();
  TestToggleInputGuard();
  TestSparringResetPolicy();
  TestBadgeLayoutGeometry();
  TestDefaultOverrideTables();
  TestPreviewCameraOrbit();
  TestThumbnailArrows();

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
