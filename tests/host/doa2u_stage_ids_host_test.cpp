// Host test for DOA2U virtual stage IDs, registry, fingerprints, and room intersection
// (src/doa4_doa2u_stage_ids.h) plus RollbackSnap trivial-copyability (src/doa4_doa2u_stage_rollback.h).
#include "../../src/doa4_doa2u_stage_ids.h"
#include "../../src/doa4_doa2u_stage_rollback.h"

#include <array>
#include <cstdio>
#include <optional>
#include <string>
#include <type_traits>
#include <vector>

using namespace doa4::doa2u_stages;

static int checks = 0, failures = 0;
#define CHECK(c)                                         \
  do {                                                   \
    ++checks;                                            \
    if (!(c)) {                                          \
      ++failures;                                        \
      std::printf("FAILED line %d: %s\n", __LINE__, #c); \
    }                                                    \
  } while (0)

namespace {

std::array<uint8_t, 32> FillFp(uint8_t v) {
  std::array<uint8_t, 32> fp{};
  fp.fill(v);
  return fp;
}

void VirtualIdBoundaries() {
  CHECK(kVirtualStageMin == 0x40u);
  CHECK(kVirtualStageMax == 0x7Eu);
  CHECK(kVirtualStageDoa2uRandom == 0x7Eu);

  for (uint8_t id : {uint8_t(0x3Fu), uint8_t(0x7Fu), uint8_t(0xFFu)}) {
    CHECK(!IsDoa2uVirtualStageId(id));
    CHECK(!IsDoa2uMatchStageId(id));
    CHECK(!IsDoa2uRandomStageId(id));
  }
  for (uint8_t id : {uint8_t(0x40u), uint8_t(0x44u), uint8_t(0x7Du)}) {
    CHECK(IsDoa2uVirtualStageId(id));
    CHECK(IsDoa2uMatchStageId(id));
    CHECK(!IsDoa2uRandomStageId(id));
  }
  CHECK(IsDoa2uVirtualStageId(0x7Eu));
  CHECK(!IsDoa2uMatchStageId(0x7Eu));
  CHECK(IsDoa2uRandomStageId(0x7Eu));
}

void RegistryAndVariants() {
  const auto fp_u = LookupVirtualStage(0x40u);
  const auto fp_c = LookupVirtualStage(0x41u);
  const auto fp_l = LookupVirtualStage(0x42u);
  const auto zack = LookupVirtualStage(0x43u);
  const auto aqua = LookupVirtualStage(0x44u);

  CHECK(fp_u && fp_u->canonical_name == "frozen_peaks" && fp_u->base_id == 0x40u && fp_u->variant_index == 0u &&
        fp_u->has_variants && fp_u->title_text && fp_u->picker_label && fp_u->spectator_label);
  CHECK(fp_c && fp_c->canonical_name == "frozen_peaks" && fp_c->base_id == 0x40u && fp_c->variant_index == 1u &&
        fp_c->has_variants && fp_c->title_text && fp_c->picker_label);
  CHECK(fp_l && fp_l->canonical_name == "frozen_peaks" && fp_l->base_id == 0x40u && fp_l->variant_index == 2u &&
        fp_l->has_variants && fp_l->title_text && fp_l->picker_label);
  CHECK(zack && zack->canonical_name == "new_zack_island" && zack->base_id == 0x43u && zack->variant_index == 0u &&
        !zack->has_variants && zack->title_text && zack->picker_label == nullptr && zack->spectator_label);
  CHECK(aqua && aqua->canonical_name == "aquarium" && aqua->base_id == 0x44u && aqua->variant_index == 0u &&
        !aqua->has_variants && aqua->title_text && aqua->picker_label == nullptr && aqua->spectator_label);

  CHECK(!LookupVirtualStage(0x3Fu).has_value());
  CHECK(!LookupVirtualStage(0x45u).has_value());
  CHECK(!LookupVirtualStage(0x7Eu).has_value());
  CHECK(!LookupVirtualStage(0xFFu).has_value());

  CHECK(BaseIdForCanonicalName("frozen_peaks") == 0x40u);
  CHECK(BaseIdForCanonicalName("new_zack_island") == 0x43u);
  CHECK(BaseIdForCanonicalName("aquarium") == 0x44u);
  CHECK(!BaseIdForCanonicalName("tatami").has_value());

  CHECK(BaseIdForSlotName("01_frozen_peaks") == 0x40u);
  CHECK(BaseIdForSlotName("Frozen_Peaks_Custom") == 0x40u);
  CHECK(BaseIdForSlotName("02_new_zack_island_bc") == 0x43u);
  CHECK(BaseIdForSlotName("my_bc_stage") == 0x43u);
  CHECK(BaseIdForSlotName("03_aquarium_sea") == 0x44u);
  CHECK(BaseIdForSlotName("deep_sea") == 0x44u);
  CHECK(!BaseIdForSlotName("unknown_dev_stage").has_value());

  CHECK(CycleDoa2uStageVariant(0x40u, 1) == 0x41u);
  CHECK(CycleDoa2uStageVariant(0x41u, 1) == 0x42u);
  CHECK(CycleDoa2uStageVariant(0x42u, 1) == 0x40u);
  CHECK(CycleDoa2uStageVariant(0x40u, -1) == 0x42u);
  CHECK(CycleDoa2uStageVariant(0x42u, -1) == 0x41u);
  CHECK(CycleDoa2uStageVariant(0x41u, -1) == 0x40u);
  CHECK(!CycleDoa2uStageVariant(0x40u, 0).has_value());
  CHECK(!CycleDoa2uStageVariant(0x43u, 1).has_value());
  CHECK(!CycleDoa2uStageVariant(0x44u, -1).has_value());
  CHECK(!CycleDoa2uStageVariant(0x7Eu, 1).has_value());
  CHECK(!CycleDoa2uStageVariant(0x17u, 1).has_value());

  CHECK(BaseDoa2uStageId(0x40u) == 0x40u);
  CHECK(BaseDoa2uStageId(0x41u) == 0x40u);
  CHECK(BaseDoa2uStageId(0x42u) == 0x40u);
  CHECK(BaseDoa2uStageId(0x43u) == 0x43u);
  CHECK(BaseDoa2uStageId(0x44u) == 0x44u);
  CHECK(BaseDoa2uStageId(0x45u) == 0x45u);
  CHECK(BaseDoa2uStageId(0x7Eu) == 0x7Eu);
  CHECK(BaseDoa2uStageId(0x17u) == 0x17u);
}

void FingerprintParsing() {
  const std::string lower = "000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f";
  const auto parsed = ParseFingerprintHex(lower);
  CHECK(parsed.has_value());
  if (parsed) {
    for (size_t i = 0; i < 32u; ++i) CHECK((*parsed)[i] == static_cast<uint8_t>(i));
  }
  const std::string upper = "000102030405060708090A0B0C0D0E0F101112131415161718191A1B1C1D1E1F";
  CHECK(ParseFingerprintHex(upper) == parsed);
  CHECK(!ParseFingerprintHex("").has_value());
  CHECK(!ParseFingerprintHex(lower.substr(0, 63)).has_value());
  CHECK(!ParseFingerprintHex(lower + "0").has_value());
  std::string bad = lower;
  bad[10] = 'g';
  CHECK(!ParseFingerprintHex(bad).has_value());
}

void RoomSharedStages() {
  const StageDigest s_fp{"frozen_peaks", 1u, FillFp(0x11u)};
  const StageDigest s_zk{"new_zack_island", 1u, FillFp(0x22u)};
  const StageDigest s_aq{"aquarium", 1u, FillFp(0x33u)};
  const StageDigest s_future_b{"zeta_arena", 2u, FillFp(0x44u)};
  const StageDigest s_future_a{"alpha_arena", 2u, FillFp(0x55u)};
  const StageDigest s_aq_diff{"aquarium", 1u, FillFp(0x99u)};

  // Unordered local stages still come out in kStageNames order.
  const std::vector<StageDigest> local = {s_aq, s_zk, s_fp};
  const std::vector<StageDigest> req_subset = {s_fp, s_aq};
  const std::vector<StageDigest> player_short = {s_fp, s_zk};
  const std::vector<StageDigest> player_diff = {s_fp, s_zk, s_aq_diff};
  const std::vector<StageDigest> empty_stages{};
  CHECK(HasMatchingStages(local, req_subset));
  CHECK(HasMatchingStages(local, empty_stages));
  CHECK(!HasMatchingStages(player_short, local));
  CHECK(!HasMatchingStages(player_diff, local));

  // 1-member solo host in room returns local stages in kStageNames order.
  const auto solo = ComputeRoomSharedStages(local, {}, {});
  CHECK((solo == std::vector<std::string>{"frozen_peaks", "new_zack_island", "aquarium"}));

  // Empty local returns empty.
  CHECK(ComputeRoomSharedStages({}, {}, {}).empty());

  // 2-member identical returns all 3 in kStageNames order (ignoring stages_version).
  const std::vector<StageDigest> peer_same = {{"frozen_peaks", 99u, FillFp(0x11u)}, s_zk, s_aq};
  const std::vector<uint32_t> one_peer = {2u};
  const auto two_same = ComputeRoomSharedStages(
      local, one_peer, [&](uint32_t n) -> std::optional<std::vector<StageDigest>> {
        return (n == 2u) ? std::optional{peer_same} : std::nullopt;
      });
  CHECK((two_same == std::vector<std::string>{"frozen_peaks", "new_zack_island", "aquarium"}));

  // 2-member where peer has extra future stage returns intersection.
  const std::vector<StageDigest> peer_extra = {s_fp, s_zk, s_aq, s_future_b};
  const auto two_extra = ComputeRoomSharedStages(
      local, one_peer, [&](uint32_t) -> std::optional<std::vector<StageDigest>> { return peer_extra; });
  CHECK((two_extra == std::vector<std::string>{"frozen_peaks", "new_zack_island", "aquarium"}));

  // Both have future stages -> kStageNames order first, then alphabetical.
  const std::vector<StageDigest> local_future = {s_future_b, s_aq, s_future_a, s_fp};
  const std::vector<StageDigest> peer_future = {s_fp, s_future_a, s_future_b, s_aq, s_zk};
  const auto ordered = ComputeRoomSharedStages(
      local_future, one_peer, [&](uint32_t) -> std::optional<std::vector<StageDigest>> { return peer_future; });
  CHECK((ordered == std::vector<std::string>{"frozen_peaks", "aquarium", "alpha_arena", "zeta_arena"}));

  // 3-member where 1 spectator has nullopt -> empty.
  const std::vector<uint32_t> two_peers = {2u, 3u};
  const auto spec_missing = ComputeRoomSharedStages(
      local, two_peers, [&](uint32_t n) -> std::optional<std::vector<StageDigest>> {
        if (n == 2u) return peer_same;
        return std::nullopt;
      });
  CHECK(spec_missing.empty());

  // 3-member where 1 spectator has empty stages -> empty.
  const auto spec_empty = ComputeRoomSharedStages(
      local, two_peers, [&](uint32_t n) -> std::optional<std::vector<StageDigest>> {
        if (n == 2u) return peer_same;
        return std::vector<StageDigest>{};
      });
  CHECK(spec_empty.empty());

  // 3-member where 1 spectator has mismatched fingerprint on every stage -> empty.
  const std::vector<StageDigest> mismatch_all = {
      {"frozen_peaks", 1u, FillFp(0xAAu)}, {"new_zack_island", 1u, FillFp(0xBBu)}, s_aq_diff};
  const auto spec_mismatch = ComputeRoomSharedStages(
      local, two_peers, [&](uint32_t n) -> std::optional<std::vector<StageDigest>> {
        if (n == 2u) return peer_same;
        return mismatch_all;
      });
  CHECK(spec_mismatch.empty());
}

void RollbackSnapTraits() {
  static_assert(std::is_trivially_copyable_v<FighterTrackSnap>);
  static_assert(std::is_trivially_copyable_v<RollbackSnap>);
  RollbackSnap s{};
  CHECK(!s.active);
  CHECK(s.gl1_slope_win_edge_ang == 0xFFFFu);
  CHECK(s.gl_rng_state == 0x3A9E5B17u);
  CHECK(s.gl2_crystal_broken.size() == 5u);
  CHECK(s.walls_crystal_off.size() == 5u);
  CHECK(s.fighter_track.size() == 2u);
  CHECK(s.fighter_track[0].prev_life == 0xFFFFu);
}

}  // namespace

int main() {
  VirtualIdBoundaries();
  RegistryAndVariants();
  FingerprintParsing();
  RoomSharedStages();
  RollbackSnapTraits();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
