// Host tests for CPU random costumes in Time Attack, Survival, and Story Mode (src/doa4_cpu_costumes.h).
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <random>
#include <set>
#include <vector>

#include "../../src/doa4_cpu_costumes.h"

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                                               \
  do {                                                                            \
    ++g_checks;                                                                   \
    if (!(expr)) {                                                                \
      ++g_failures;                                                               \
      std::printf("FAIL (%s:%d): %s\n", __FILE__, __LINE__, #expr);               \
    }                                                                             \
  } while (0)

struct FakeGuest {
  std::map<uint32_t, uint8_t> mem;

  uint8_t Read(uint32_t a) const {
    auto it = mem.find(a);
    return it == mem.end() ? uint8_t{0} : it->second;
  }
  void Write(uint32_t a, uint8_t v) { mem[a] = v; }
  void WriteBe32(uint32_t a, uint32_t v) {
    Write(a + 0, uint8_t(v >> 24));
    Write(a + 1, uint8_t(v >> 16));
    Write(a + 2, uint8_t(v >> 8));
    Write(a + 3, uint8_t(v));
  }
  doa4::GuestBytes Bytes() {
    return doa4::GuestBytes{[this](uint32_t a) { return Read(a); },
                            [this](uint32_t a, uint8_t v) { Write(a, v); }};
  }

  // Installs a character's costume table using a compact synthetic region at 0x84000000 + charId * 0x200.
  void SetCharCostumes(uint8_t char_id, const std::vector<std::vector<uint8_t>>& costumes) {
    const uint32_t list_ptr = 0x84000000u + uint32_t(char_id) * 0x200u;
    const uint32_t var_ptr = list_ptr + 0x100u;
    uint32_t len = 0;
    for (size_t c = 0; c < costumes.size(); ++c) {
      Write(var_ptr + uint32_t(c), uint8_t(costumes[c].size()));
      for (uint8_t m : costumes[c]) {
        Write(list_ptr + len, m);
        ++len;
      }
    }
    Write(doa4::costumes::kMaxTable + char_id, uint8_t(costumes.size()));
    Write(doa4::costumes::kLenTable + char_id, uint8_t(len));
    WriteBe32(doa4::costumes::kListTable + 4u * char_id, list_ptr);
    WriteBe32(doa4::costumes::kVarTable + 4u * char_id, var_ptr);
  }
};

void TestModeGating() {
  namespace cc = doa4::cpu_costumes;
  CHECK(cc::ModeFromByte(3) == cc::Mode::kStory);
  CHECK(cc::ModeFromByte(4) == cc::Mode::kTimeAttack);
  CHECK(cc::ModeFromByte(5) == cc::Mode::kSurvival);
  CHECK(cc::ModeFromByte(0) == cc::Mode::kOther);
  CHECK(cc::ModeFromByte(1) == cc::Mode::kOther);
  CHECK(cc::ModeFromByte(2) == cc::Mode::kOther);
  CHECK(cc::ModeFromByte(6) == cc::Mode::kOther);

  // Time Attack & Survival: always on offline & non-vanilla, regardless of story toggle.
  CHECK(cc::ShouldRandomize(cc::Mode::kTimeAttack, false, false, false));
  CHECK(cc::ShouldRandomize(cc::Mode::kTimeAttack, false, false, true));
  CHECK(cc::ShouldRandomize(cc::Mode::kSurvival, false, false, false));
  CHECK(cc::ShouldRandomize(cc::Mode::kSurvival, false, false, true));

  // Story: gated by story_toggle_on.
  CHECK(!cc::ShouldRandomize(cc::Mode::kStory, false, false, false));
  CHECK(cc::ShouldRandomize(cc::Mode::kStory, false, false, true));

  // Online or Vanilla Only: always off for every mode.
  for (cc::Mode m : {cc::Mode::kStory, cc::Mode::kTimeAttack, cc::Mode::kSurvival, cc::Mode::kOther}) {
    CHECK(!cc::ShouldRandomize(m, true, false, true));
    CHECK(!cc::ShouldRandomize(m, false, true, true));
    CHECK(!cc::ShouldRandomize(m, true, true, true));
  }
  CHECK(!cc::ShouldRandomize(cc::Mode::kOther, false, false, true));
}

void TestEnumerateAndGuardFiltering() {
  namespace cc = doa4::cpu_costumes;
  FakeGuest fg;
  // Character 5 (Kasumi):
  //   COS 0: variants {0, 1}
  //   COS 1: variants {2} (will be marked empty_slot -> whole costume skipped)
  //   COS 2: variants {3, 4, 5} (model 4 marked empty_slot, model 5 >= records[5]=5 -> only {3} survives)
  fg.SetCharCostumes(5, {{0, 1}, {2}, {3, 4, 5}});

  doa4::costumes::GuardState guard{};
  guard.empty_slot[5].insert(2);
  guard.empty_slot[5].insert(4);
  guard.records[5] = 5;

  const auto all = cc::EnumerateCostumes(fg.Bytes(), 5, nullptr);
  CHECK(all.size() == 3);
  CHECK(all[0].costume == 0 && all[0].models.size() == 2);
  CHECK(all[1].costume == 1 && all[1].models.size() == 1);
  CHECK(all[2].costume == 2 && all[2].models.size() == 3);

  const auto filtered = cc::EnumerateCostumes(fg.Bytes(), 5, &guard);
  CHECK(filtered.size() == 2);
  CHECK(filtered[0].costume == 0 && filtered[0].models == std::vector<uint8_t>({0, 1}));
  CHECK(filtered[1].costume == 2 && filtered[1].models == std::vector<uint8_t>({3}));

  CHECK(cc::CostumeOfModel(fg.Bytes(), 5, 0) == 0);
  CHECK(cc::CostumeOfModel(fg.Bytes(), 5, 1) == 0);
  CHECK(cc::CostumeOfModel(fg.Bytes(), 5, 2) == 1);
  CHECK(cc::CostumeOfModel(fg.Bytes(), 5, 5) == 2);
  CHECK(!cc::CostumeOfModel(fg.Bytes(), 5, 99).has_value());

  // Out-of-range charId and empty tables.
  CHECK(cc::EnumerateCostumes(fg.Bytes(), 25, nullptr).empty());
  CHECK(cc::EnumerateCostumes(fg.Bytes(), 0, nullptr).empty());
}

void TestTwoStageFairnessAndMirrorAvoidance() {
  namespace cc = doa4::cpu_costumes;
  FakeGuest fg;
  // Character 10: COS 0 has 10 variants (DOA2U-style U*R), COS 1 has 1 variant (retail/DOA3/colour).
  fg.SetCharCostumes(10, {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}, {10}});

  std::mt19937 rng(0x12345678u);
  auto draw31 = [&]() -> uint32_t { return rng() & 0x7FFFFFFFu; };

  uint32_t cos0_hits = 0;
  uint32_t cos1_hits = 0;
  std::array<uint32_t, 10> var_hits{};
  constexpr uint32_t kTrials = 4000;
  for (uint32_t i = 0; i < kTrials; ++i) {
    const auto m = cc::PickModel(fg.Bytes(), 10, {}, nullptr, draw31);
    CHECK(m.has_value());
    if (*m < 10) {
      ++cos0_hits;
      ++var_hits[*m];
    } else {
      CHECK(*m == 10);
      ++cos1_hits;
    }
  }
  // Two-stage pick gives ~50/50 between COS 0 and COS 1 (not 10:1).
  CHECK(cos0_hits > 1700 && cos0_hits < 2300);
  CHECK(cos1_hits > 1700 && cos1_hits < 2300);
  for (uint32_t v = 0; v < 10; ++v) {
    CHECK(var_hits[v] > 120 && var_hits[v] < 280);
  }

  // Mirror avoidance: player wearing COS 0 variant 3 -> CPU must never pick ANY variant of COS 0.
  const std::array<cc::AvoidFighter, 1> avoid_cos0{{{10, 3}}};
  for (uint32_t i = 0; i < 64; ++i) {
    const auto m = cc::PickModel(fg.Bytes(), 10, avoid_cos0, nullptr, draw31);
    CHECK(m.has_value() && *m == 10);
  }

  // Single costume with multiple variants: fallback avoids just the player's exact model.
  fg.SetCharCostumes(11, {{20, 21, 22}});
  const std::array<cc::AvoidFighter, 1> avoid_m20{{{11, 20}}};
  std::set<uint8_t> seen11;
  for (uint32_t i = 0; i < 64; ++i) {
    const auto m = cc::PickModel(fg.Bytes(), 11, avoid_m20, nullptr, draw31);
    CHECK(m.has_value() && *m != 20);
    seen11.insert(*m);
  }
  CHECK(seen11 == std::set<uint8_t>({21, 22}));

  // Single costume with single model: returns that 1 model safely.
  fg.SetCharCostumes(12, {{30}});
  const std::array<cc::AvoidFighter, 1> avoid_m30{{{12, 30}}};
  const auto m12 = cc::PickModel(fg.Bytes(), 12, avoid_m30, nullptr, draw31);
  CHECK(m12.has_value() && *m12 == 30);

  // Tag avoidance: two player characters; avoiding both costumes on same char if present.
  fg.SetCharCostumes(13, {{40}, {41}, {42}});
  const std::array<cc::AvoidFighter, 2> avoid_tag{{{13, 40}, {13, 41}}};
  for (uint32_t i = 0; i < 32; ++i) {
    const auto m = cc::PickModel(fg.Bytes(), 13, avoid_tag, nullptr, draw31);
    CHECK(m.has_value() && *m == 42);
  }
}

void TestSurvivalSingleAndTag() {
  namespace cc = doa4::cpu_costumes;
  FakeGuest fg;
  fg.SetCharCostumes(5, {{0, 1}, {2}, {3, 4}});
  fg.SetCharCostumes(17, {{0}, {1}, {2}, {3}});  // Spartan-458 with custom colour costumes

  std::mt19937 rng(0xCAFEBABEu);
  auto draw31 = [&]() -> uint32_t { return rng() & 0x7FFFFFFFu; };

  // Survival Single: player is char 5 wearing model 1 (COS 0).
  fg.Write(cc::kTagFlagAddr, 0);
  fg.Write(cc::kSinglePlayerRecAddr + 1, 5);
  fg.Write(cc::kSinglePlayerRecAddr + 2, 1);

  std::set<uint8_t> seen_single;
  for (uint32_t i = 0; i < 200; ++i) {
    const uint8_t m = cc::RandomizeSurvivalPick(fg.Bytes(), 5, 0, nullptr, draw31);
    CHECK(m != 0 && m != 1);  // Avoids COS 0
    seen_single.insert(m);
  }
  CHECK(seen_single == std::set<uint8_t>({2, 3, 4}));

  // Survival Tag: P2 side (kPlayersAddr != 1 -> side 1), player team = (char 5 model 2 [COS 1], char 17 model 0 [COS 0]).
  fg.Write(cc::kTagFlagAddr, 1);
  fg.Write(cc::kPlayersAddr, 0);  // side = 1
  fg.Write(cc::kTagPlayerCharsAddr + 15 + 0, 5);
  fg.Write(cc::kTagPlayerModelsAddr + 15 + 0, 2);
  fg.Write(cc::kTagPlayerCharsAddr + 15 + 1, 17);
  fg.Write(cc::kTagPlayerModelsAddr + 15 + 1, 0);

  std::set<uint8_t> seen_spartan;
  for (uint32_t i = 0; i < 200; ++i) {
    const uint8_t m5 = cc::RandomizeSurvivalPick(fg.Bytes(), 5, 0, nullptr, draw31);
    CHECK(m5 != 2);
    const uint8_t m17 = cc::RandomizeSurvivalPick(fg.Bytes(), 17, 0, nullptr, draw31);
    CHECK(m17 != 0);
    seen_spartan.insert(m17);
  }
  CHECK(seen_spartan == std::set<uint8_t>({1, 2, 3}));

  // Fallback when CPU char has no table entries.
  CHECK(cc::RandomizeSurvivalPick(fg.Bytes(), 24, 7, nullptr, draw31) == 7);
}

void TestTimeAttackSingleAndTag() {
  namespace cc = doa4::cpu_costumes;
  FakeGuest fg;
  for (uint8_t c = 0; c < 10; ++c) {
    fg.SetCharCostumes(c, {{0}, {1}, {2}, {3, 4}});
    fg.Write(cc::kCharToSlotAddr + c, uint8_t(c + 2));  // non-identity slot map to test indirection
  }

  std::mt19937 rng(0x55AA1234u);
  auto draw31 = [&]() -> uint32_t { return rng() & 0x7FFFFFFFu; };

  // Time Attack Single: P1 side (kPlayersAddr == 1 -> side 0), player is char 3 wearing model 3 (COS 3).
  fg.Write(cc::kPlayersAddr, 1);
  fg.Write(cc::kPlayersAddr + 1, 3);
  fg.Write(cc::kPlayersAddr + 2, 3);
  for (uint8_t i = 0; i < 8; ++i) {
    fg.Write(cc::kOppCharsAddr + i, i);
    fg.Write(cc::kOppModelsAddr + i, 99);
  }

  std::set<uint8_t> seen_c3;
  std::set<uint8_t> seen_c0;
  for (int run = 0; run < 100; ++run) {
    const uint32_t n = cc::RandomizeTimeAttackSingle(fg.Bytes(), nullptr, draw31);
    CHECK(n == 8);
    const uint8_t m3 = fg.Read(cc::kOppModelsAddr + 3);
    CHECK(m3 != 3 && m3 != 4);  // Avoids COS 3 ({3, 4})
    seen_c3.insert(m3);
    seen_c0.insert(fg.Read(cc::kOppModelsAddr + 0));
  }
  CHECK(seen_c3 == std::set<uint8_t>({0, 1, 2}));
  CHECK(seen_c0 == std::set<uint8_t>({0, 1, 2, 3, 4}));

  // Time Attack Tag: 5 pairs (10 fighters = chars 0..9), player team side 0 = (char 2 model 1, char 7 model 4 [COS 3]).
  fg.Write(cc::kPlayersAddr, 1);
  fg.Write(cc::kTagPlayerCharsAddr + 0, 2);
  fg.Write(cc::kTagPlayerModelsAddr + 0, 1);
  fg.Write(cc::kTagPlayerCharsAddr + 1, 7);
  fg.Write(cc::kTagPlayerModelsAddr + 1, 4);
  for (uint8_t i = 0; i < 10; ++i) {
    fg.Write(cc::kTaTagPairsAddr + i, i);
    fg.Write(cc::kTaTagModelsAddr + uint8_t(i + 2), 99);
  }

  std::set<uint8_t> tag_seen_c2;
  std::set<uint8_t> tag_seen_c7;
  for (int run = 0; run < 100; ++run) {
    const uint32_t n = cc::RandomizeTimeAttackTag(fg.Bytes(), nullptr, draw31);
    CHECK(n == 10);
    const uint8_t m2 = fg.Read(cc::kTaTagModelsAddr + 4);  // slot for char 2 = 4
    const uint8_t m7 = fg.Read(cc::kTaTagModelsAddr + 9);  // slot for char 7 = 9
    CHECK(m2 != 1);
    CHECK(m7 != 3 && m7 != 4);
    tag_seen_c2.insert(m2);
    tag_seen_c7.insert(m7);
  }
  CHECK(tag_seen_c2 == std::set<uint8_t>({0, 2, 3, 4}));
  CHECK(tag_seen_c7 == std::set<uint8_t>({0, 1, 2}));
}

void TestStoryAndStoryTimeAttackIncludingAlphaColours() {
  namespace cc = doa4::cpu_costumes;
  FakeGuest fg;
  fg.SetCharCostumes(5, {{0}, {1}, {2, 3}});
  fg.SetCharCostumes(13, {{0}, {1}, {2}});
  // Alpha-152 (charId 16): retail COS 1 (model 0) + custom colour models 1..6.
  fg.SetCharCostumes(16, {{0}, {1}, {2}, {3}, {4}, {5}, {6}});

  // Player = char 5 wearing model 0.
  fg.Write(cc::kSinglePlayerRecAddr + 1, 5);
  fg.Write(cc::kSinglePlayerRecAddr + 2, 0);
  fg.Write(cc::kNumBoutsAddr, 3);

  auto init_bouts = [&]() {
    // Bout 0: single opponent char 5 (mirror), no partner (0xFE).
    fg.Write(cc::kStoryBoutsAddr + 0 * 20 + 9, 5);
    fg.Write(cc::kStoryBoutsAddr + 0 * 20 + 10, 1);
    fg.Write(cc::kStoryBoutsAddr + 0 * 20 + 11, 0xFE);
    fg.Write(cc::kStoryBoutsAddr + 0 * 20 + 12, 0xAA);
    fg.Write(cc::kOppCharsAddr + 0, 5);
    fg.Write(cc::kOppModelsAddr + 0, 1);

    // Bout 1: tag bout char 13 + partner char 5.
    fg.Write(cc::kStoryBoutsAddr + 1 * 20 + 9, 13);
    fg.Write(cc::kStoryBoutsAddr + 1 * 20 + 10, 0);
    fg.Write(cc::kStoryBoutsAddr + 1 * 20 + 11, 5);
    fg.Write(cc::kStoryBoutsAddr + 1 * 20 + 12, 1);
    fg.Write(cc::kOppCharsAddr + 1, 13);
    fg.Write(cc::kOppModelsAddr + 1, 0);

    // Bout 2: final boss Alpha-152 (char 16), no partner.
    fg.Write(cc::kStoryBoutsAddr + 2 * 20 + 9, 16);
    fg.Write(cc::kStoryBoutsAddr + 2 * 20 + 10, 0);
    fg.Write(cc::kStoryBoutsAddr + 2 * 20 + 11, 0xFE);
    fg.Write(cc::kStoryBoutsAddr + 2 * 20 + 12, 0xBB);
    fg.Write(cc::kOppCharsAddr + 2, 16);
    fg.Write(cc::kOppModelsAddr + 2, 0);
  };

  std::mt19937 rng(0xDEADBEEFu);
  auto draw31 = [&]() -> uint32_t { return rng() & 0x7FFFFFFFu; };

  std::set<uint8_t> alpha_seen;
  std::set<uint8_t> partner_seen;
  for (int run = 0; run < 200; ++run) {
    init_bouts();
    const uint32_t n = cc::RandomizeStoryOrStoryTa(fg.Bytes(), cc::Mode::kStory, nullptr, draw31);
    CHECK(n == 4);  // 3 opp1 + 1 opp2

    // Bout 0: mirror of player -> never model 0; mirror array matches entry+10; unused partner untouched.
    const uint8_t b0_m = fg.Read(cc::kStoryBoutsAddr + 0 * 20 + 10);
    CHECK(b0_m != 0);
    CHECK(fg.Read(cc::kOppModelsAddr + 0) == b0_m);
    CHECK(fg.Read(cc::kStoryBoutsAddr + 0 * 20 + 12) == 0xAA);

    // Bout 1: opp1 + partner both updated, partner avoids player model 0.
    const uint8_t b1_m1 = fg.Read(cc::kStoryBoutsAddr + 1 * 20 + 10);
    const uint8_t b1_m2 = fg.Read(cc::kStoryBoutsAddr + 1 * 20 + 12);
    CHECK(fg.Read(cc::kOppModelsAddr + 1) == b1_m1);
    CHECK(b1_m2 != 0);
    partner_seen.insert(b1_m2);

    // Bout 2: Alpha-152 picks across retail + custom colours; mirror array matches entry+10.
    const uint8_t alpha_m = fg.Read(cc::kStoryBoutsAddr + 2 * 20 + 10);
    CHECK(fg.Read(cc::kOppModelsAddr + 2) == alpha_m);
    CHECK(fg.Read(cc::kStoryBoutsAddr + 2 * 20 + 12) == 0xBB);
    alpha_seen.insert(alpha_m);
  }
  CHECK(alpha_seen == std::set<uint8_t>({0, 1, 2, 3, 4, 5, 6}));
  CHECK(partner_seen == std::set<uint8_t>({1, 2, 3}));

  // Story-table Time Attack (Mode::kTimeAttack): never touches entry+12 even if entry+11 < 25.
  init_bouts();
  fg.Write(cc::kStoryBoutsAddr + 1 * 20 + 12, 0xCC);
  const uint32_t ta_n = cc::RandomizeStoryOrStoryTa(fg.Bytes(), cc::Mode::kTimeAttack, nullptr, draw31);
  CHECK(ta_n == 3);
  CHECK(fg.Read(cc::kStoryBoutsAddr + 1 * 20 + 12) == 0xCC);
}

}  // namespace

int main() {
  TestModeGating();
  TestEnumerateAndGuardFiltering();
  TestTwoStageFairnessAndMirrorAvoidance();
  TestSurvivalSingleAndTag();
  TestTimeAttackSingleAndTag();
  TestStoryAndStoryTimeAttackIncludingAlphaColours();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
