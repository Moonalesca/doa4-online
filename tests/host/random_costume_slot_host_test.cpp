// Host test for the per-character RANDOM costume slot & variant policy module
// (src/doa4_random_costume_slot.h/.cpp). Built and run by run_random_costume_slot_test.bat.

#include "../../src/doa4_random_costume_slot.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <set>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::random_costume_slot;
namespace lib = doa4::library;

namespace {

lib::PartRef MakePart(const char* id, const char* tpr_name) {
  lib::PartRef p;
  p.kind = lib::PartRef::Kind::kPart;
  p.id = id;
  p.files.tpr.name = tpr_name;
  return p;
}

lib::PartRef MakeNone() {
  lib::PartRef p;
  p.kind = lib::PartRef::Kind::kNone;
  return p;
}

lib::Outfit MakeLeonOutfit(const char* label, const char* g1_tpr = "leo03-ed.tpr",
                           const char* g2_tpr = "leo04-ed.tpr", const char* g3_tpr = "leo06-ed.tpr") {
  lib::Outfit o;
  o.character = lib::kLeon;
  o.label = label;
  o.underwear = 1;
  o.parts = {MakeNone(), MakePart("g1", g1_tpr), MakePart("g2", g2_tpr), MakePart("g3", g3_tpr)};
  return o;
}

struct SplitMix31 {
  uint64_t state = 0x9E3779B97F4A7C15ull;
  uint32_t draws = 0;
  uint32_t operator()() {
    ++draws;
    state ^= state >> 12;
    state ^= state << 25;
    state ^= state >> 27;
    return uint32_t((state * 0x2545F4914F6CDD1Dull) >> 33);
  }
};

}  // namespace

int main() {
  // 1. ListCountWithRandom / ActualCountFromList / IsRandomCursor & 254 cap (no uint8_t wrap).
  {
    CHECK(kMaxRealCostumes == 254u);
    CHECK(kRandomCostumeSentinel == 0xFEu);

    CHECK(ListCountWithRandom(0) == 0u);
    CHECK(ListCountWithRandom(1) == 2u);
    CHECK(ListCountWithRandom(10) == 11u);
    CHECK(ListCountWithRandom(254) == 255u);
    CHECK(ListCountWithRandom(255) == 255u);
    CHECK(ListCountWithRandom(300) == 255u);

    CHECK(ActualCountFromList(0) == 0u);
    CHECK(ActualCountFromList(1) == 1u);
    CHECK(ActualCountFromList(2) == 1u);
    CHECK(ActualCountFromList(11) == 10u);
    CHECK(ActualCountFromList(255) == 254u);

    CHECK(!IsRandomCursor(0, 0));
    CHECK(!IsRandomCursor(0, 1));
    CHECK(IsRandomCursor(1, 2));
    CHECK(!IsRandomCursor(0, 2));
    CHECK(IsRandomCursor(10, 11));
    CHECK(!IsRandomCursor(9, 11));
    CHECK(!IsRandomCursor(11, 11));
    CHECK(IsRandomCursor(254, 255));
    CHECK(!IsRandomCursor(253, 255));
  }

  // 2. UnderwearButtonFromConfirm: A=0, X=1, Y=2, Start=3, Lei Fang Y+held (4..9 at confirm sites)->2, OOB->0.
  {
    CHECK(UnderwearButtonFromConfirm(0x8252533Cu, 0) == 0u);
    CHECK(UnderwearButtonFromConfirm(0x82525370u, 1) == 1u);
    CHECK(UnderwearButtonFromConfirm(0x8252550Cu, 2) == 2u);
    CHECK(UnderwearButtonFromConfirm(0x8252550Cu, 3) == 3u);
    // Lei Fang Y+held confirm sites (r5 = 4..9 -> Y = 2).
    CHECK(UnderwearButtonFromConfirm(0x82525440u, 4) == 2u);
    CHECK(UnderwearButtonFromConfirm(0x82525474u, 5) == 2u);
    CHECK(UnderwearButtonFromConfirm(0x825254A8u, 6) == 2u);
    CHECK(UnderwearButtonFromConfirm(0x825254D8u, 7) == 2u);
    CHECK(UnderwearButtonFromConfirm(0x825253D0u, 8) == 2u);
    CHECK(UnderwearButtonFromConfirm(0x82525410u, 9) == 2u);
    // Out-of-range or non-confirm lr for r5 4..9 -> 0.
    CHECK(UnderwearButtonFromConfirm(0x8252550Cu, -1) == 0u);
    CHECK(UnderwearButtonFromConfirm(0x8252550Cu, 10) == 0u);
    CHECK(UnderwearButtonFromConfirm(0xDEADBEEFu, 5) == 0u);
    CHECK(UnderwearButtonFromConfirm(0u, 0) == 0u);
    CHECK(UnderwearButtonFromConfirm(0u, 3) == 3u);
  }

  // 3. PolicyFromOutfit, PolicyFromRemoteCatalogEntry, and local registry.
  {
    // Kasumi (5) h0..h3, U=4, R=4 -> kHairstyle, default_row=0.
    lib::Outfit kas;
    kas.character = 5;
    kas.label = "kas00";
    kas.underwear = 4;
    kas.parts = {MakePart("h0", "kas00-h0.tpr"), MakePart("h1", "kas00-h1.tpr"),
                 MakePart("h2", "kas00-h2.tpr"), MakePart("h3", "kas00-h3.tpr")};
    CHECK(PolicyFromOutfit(kas) == (PartsPolicy{PartsKind::kHairstyle, 4, 4, 0}));

    // Lei Fang (12) h0..h3, U=1, R=4 -> kHairstyle, default_row=0.
    lib::Outfit lei;
    lei.character = 12;
    lei.label = "lei00";
    lei.underwear = 1;
    lei.parts = {MakePart("h0", "lei-h0.tpr"), MakePart("h1", "lei-h1.tpr"),
                 MakePart("h2", "lei-h2.tpr"), MakePart("h3", "lei-h3.tpr")};
    CHECK(PolicyFromOutfit(lei) == (PartsPolicy{PartsKind::kHairstyle, 4, 1, 0}));

    // Single-row outfit (R=1, U=4) -> kNone, default_row=0.
    lib::Outfit single;
    single.character = 5;
    single.label = "kas09";
    single.underwear = 4;
    single.parts = {MakeNone()};
    CHECK(PolicyFromOutfit(single) == (PartsPolicy{PartsKind::kNone, 1, 4, 0}));

    // Leon (8) glasses outfits: leo03->1, leo04->2, leo06->3; leo00/01/02/05->0.
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo03")) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 1}));
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo04")) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 2}));
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo06")) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 3}));
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo06", "leo03-ed.tpr", "leo04-ed.tpr", "LEO06-ED.TPR")) ==
          (PartsPolicy{PartsKind::kAccessory, 4, 1, 3}));
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo00")) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 0}));
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo01")) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 0}));
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo02")) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 0}));
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo05")) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 0}));
    // Prefix boundary: leo03 must NOT match leo030-ed.tpr.
    CHECK(PolicyFromOutfit(MakeLeonOutfit("leo03", "leo030-ed.tpr", "leo04-ed.tpr", "leo06-ed.tpr")) ==
          (PartsPolicy{PartsKind::kAccessory, 4, 1, 0}));
    // Leon with kNone at non-zero row and no matching tpr falls back to first kNone row.
    lib::Outfit leo_reordered;
    leo_reordered.character = lib::kLeon;
    leo_reordered.label = "leo01";
    leo_reordered.underwear = 1;
    leo_reordered.parts = {MakePart("g1", "leo03-ed.tpr"), MakeNone(), MakePart("g2", "leo04-ed.tpr")};
    CHECK(PolicyFromOutfit(leo_reordered) == (PartsPolicy{PartsKind::kAccessory, 3, 1, 1}));

    // PolicyFromRemoteCatalogEntry.
    CHECK(PolicyFromRemoteCatalogEntry(lib::kLeon, 1, 4, 2) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 2}));
    CHECK(PolicyFromRemoteCatalogEntry(lib::kLeon, 1, 4, 4) == (PartsPolicy{PartsKind::kAccessory, 4, 1, 0}));
    CHECK(PolicyFromRemoteCatalogEntry(5, 4, 4, 3) == (PartsPolicy{PartsKind::kHairstyle, 4, 4, 0}));
    CHECK(PolicyFromRemoteCatalogEntry(5, 4, 1, 0) == (PartsPolicy{PartsKind::kNone, 1, 4, 0}));
    CHECK(PolicyFromRemoteCatalogEntry(5, 0, 0, 0) == (PartsPolicy{PartsKind::kNone, 1, 1, 0}));

    // Local policy registry.
    ClearLocalPolicies();
    CHECK(!LocalPolicyOf(lib::kLeon, 10).has_value());
    CHECK(!LocalPolicyOf(-1, 0).has_value());
    CHECK(!LocalPolicyOf(25, 0).has_value());
    const PartsPolicy leo04_pol{PartsKind::kAccessory, 4, 1, 2};
    SetLocalPolicies(lib::kLeon, {{10, leo04_pol}});
    CHECK(LocalPolicyOf(lib::kLeon, 10) == std::optional<PartsPolicy>(leo04_pol));
    CHECK(!LocalPolicyOf(lib::kLeon, 11).has_value());
    ClearLocalPolicies();
    CHECK(!LocalPolicyOf(lib::kLeon, 10).has_value());
  }

  // 4. RetailHairstyleVariants (verified against retail DOA4 default.xex tables).
  {
    // Kasumi (5): cos 0..6 all have 4 hairstyles {0, 1, 2, 3}.
    for (uint8_t cos = 0; cos < 7; ++cos) {
      const RetailHairstyles hs = RetailHairstyleVariants(5, cos, 4);
      CHECK(hs.count == 4u);
      CHECK(hs.variants[0] == 0u && hs.variants[1] == 1u && hs.variants[2] == 2u && hs.variants[3] == 3u);
    }
    // Respects smaller var_count clamp.
    {
      const RetailHairstyles hs = RetailHairstyleVariants(5, 0, 2);
      CHECK(hs.count == 2u && hs.variants[0] == 0u && hs.variants[1] == 1u);
    }
    // Lei Fang (12): cos 0, 1, 3, 4 have 9 distinct hairstyle/ribbon variants {0,1,2,4,5,6,7,8,9}.
    for (uint8_t cos : {uint8_t(0), uint8_t(1), uint8_t(3), uint8_t(4)}) {
      const RetailHairstyles hs = RetailHairstyleVariants(12, cos, 10);
      CHECK(hs.count == 9u);
      const std::array<uint8_t, 9> want{0, 1, 2, 4, 5, 6, 7, 8, 9};
      bool match = (hs.count == want.size());
      for (size_t i = 0; i < want.size() && match; ++i) match = (hs.variants[i] == want[i]);
      CHECK(match);
    }
    // Lei Fang (12): cos 2, 5, 6 have 2 distinct hairstyles {0, 1}.
    for (uint8_t cos : {uint8_t(2), uint8_t(5), uint8_t(6)}) {
      const RetailHairstyles hs = RetailHairstyleVariants(12, cos, 10);
      CHECK(hs.count == 2u && hs.variants[0] == 0u && hs.variants[1] == 1u);
    }
    // Lisa (15) mask/glasses variants -> stay at {0}.
    for (uint8_t cos = 0; cos < 5; ++cos) {
      const RetailHairstyles hs = RetailHairstyleVariants(15, cos, 4);
      CHECK(hs.count == 1u && hs.variants[0] == 0u);
    }
    // Hitomi (21) cos 7 glasses/body swap -> stay at {0}.
    {
      const RetailHairstyles hs = RetailHairstyleVariants(21, 7, 4);
      CHECK(hs.count == 1u && hs.variants[0] == 0u);
    }
    // Other characters (Leon, Tina, Zack, Bayman, Bass, Gen Fu, Jann Lee, etc.) -> {0}.
    for (uint8_t ch : {uint8_t(0), uint8_t(1), uint8_t(2), uint8_t(6), uint8_t(7), uint8_t(8), uint8_t(9),
                       uint8_t(10), uint8_t(13), uint8_t(20), uint8_t(24)}) {
      const RetailHairstyles hs = RetailHairstyleVariants(ch, 0, 4);
      CHECK(hs.count == 1u && hs.variants[0] == 0u);
    }
    // var_count <= 1 always returns {0}.
    CHECK(RetailHairstyleVariants(5, 0, 1).count == 1u && RetailHairstyleVariants(5, 0, 1).variants[0] == 0u);
    CHECK(RetailHairstyleVariants(12, 0, 0).count == 1u && RetailHairstyleVariants(12, 0, 0).variants[0] == 0u);
  }

  // 5. RollRandomCostumeAndVariant: uniformity, hairstyles, Leon glasses, underwear, mirror avoid, edge cases.
  {
    // 5a. Uniformity across 0..11 over 2,400 draws; never returns actual_count or 0xFE.
    SplitMix31 rng;
    std::array<uint32_t, 12> hits{};
    RollInput in;
    in.character = 1;  // Tina
    in.actual_count = 12;
    in.retail_max = 5;
    for (int i = 0; i < 2400; ++i) {
      const RollResult r = RollRandomCostumeAndVariant(in, [](uint8_t) { return CostumeMeta{}; }, std::ref(rng));
      CHECK(r.costume < 12u && r.costume != kRandomCostumeSentinel);
      CHECK(r.variant == 0u);
      ++hits[r.costume];
    }
    for (uint32_t c = 0; c < 12; ++c) CHECK(hits[c] > 120u && hits[c] < 280u);

    // 5b. Kasumi DOA2U outfit rolls all 0..3 hairstyles and honors underwear button (0..3, fallback 0 when >= U).
    for (uint8_t btn = 0; btn < 4; ++btn) {
      SplitMix31 krng;
      RollInput kin;
      kin.character = 5;
      kin.actual_count = 1;
      kin.retail_max = 0;
      kin.underwear_button = btn;
      std::array<uint32_t, 4> rows{};
      for (int i = 0; i < 400; ++i) {
        const RollResult r = RollRandomCostumeAndVariant(
            kin,
            [](uint8_t) {
              CostumeMeta m;
              m.doa2u = PartsPolicy{PartsKind::kHairstyle, 4, 4, 0};
              return m;
            },
            std::ref(krng));
        CHECK(r.costume == 0u);
        CHECK(r.variant % 4u == btn);
        ++rows[r.variant / 4u];
      }
      for (uint32_t row = 0; row < 4; ++row) CHECK(rows[row] > 50u);
    }
    // Underwear button >= U falls back to 0 (e.g., U=2, btn=3 -> u=0).
    {
      SplitMix31 ur;
      RollInput uin;
      uin.character = 12;
      uin.actual_count = 1;
      uin.underwear_button = 3;
      const RollResult r = RollRandomCostumeAndVariant(
          uin,
          [](uint8_t) {
            CostumeMeta m;
            m.doa2u = PartsPolicy{PartsKind::kHairstyle, 4, 2, 0};
            return m;
          },
          ur);
      CHECK(r.variant % 2u == 0u);
    }

    // 5c. Leon DOA2U: leo03->1, leo04->2, leo06->3, leo00/01/02/05->0 across 1,000 draws each, 0 extra RNG draws!
    struct LeonCase {
      const char* label;
      uint8_t expected_row;
    };
    const std::array<LeonCase, 7> leon_cases{{
        {"leo00", 0}, {"leo01", 0}, {"leo02", 0}, {"leo03", 1}, {"leo04", 2}, {"leo05", 0}, {"leo06", 3},
    }};
    for (const auto& lc : leon_cases) {
      const PartsPolicy pol = PolicyFromOutfit(MakeLeonOutfit(lc.label));
      SplitMix31 lrng;
      RollInput lin;
      lin.character = lib::kLeon;
      lin.actual_count = 1;  // 0 draws for costume, 0 draws for accessory!
      lin.retail_max = 0;
      bool all_match = true;
      for (int i = 0; i < 1000; ++i) {
        const RollResult r = RollRandomCostumeAndVariant(
            lin, [pol](uint8_t) { return CostumeMeta{pol, 1}; }, std::ref(lrng));
        if (r.costume != 0u || r.variant != lc.expected_row) all_match = false;
      }
      CHECK(all_match);
      CHECK(lrng.draws == 0u);
    }

    // 5d. Retail DOA4 hairstyle costumes roll all verified variants; retail accessory costumes stay on variant 0.
    {
      // Lei Fang cos 0 (var=10) -> all 9 distinct variants seen, never duplicate 3.
      SplitMix31 lrng;
      RollInput lin;
      lin.character = 12;
      lin.actual_count = 1;
      lin.retail_max = 7;
      std::set<uint8_t> seen;
      for (int i = 0; i < 600; ++i) {
        const RollResult r = RollRandomCostumeAndVariant(
            lin, [](uint8_t) { return CostumeMeta{std::nullopt, 10}; }, std::ref(lrng));
        CHECK(r.costume == 0u && r.variant != 3u && r.variant < 10u);
        seen.insert(r.variant);
      }
      CHECK(seen.size() == 9u);
    }
    {
      // Lisa cos 0 (var=4, mask) -> ALWAYS variant 0, 0 extra RNG draws.
      SplitMix31 lrng;
      RollInput lin;
      lin.character = 15;
      lin.actual_count = 1;
      lin.retail_max = 5;
      for (int i = 0; i < 100; ++i) {
        const RollResult r = RollRandomCostumeAndVariant(
            lin, [](uint8_t) { return CostumeMeta{std::nullopt, 4}; }, std::ref(lrng));
        CHECK(r.costume == 0u && r.variant == 0u);
      }
      CHECK(lrng.draws == 0u);
    }

    // 5e. Mirror-match avoid_costume bumps deterministically (+1 mod actual_count) with ZERO extra RNG draws.
    {
      uint32_t draws = 0;
      RollInput min;
      min.character = 1;
      min.actual_count = 5;
      min.retail_max = 5;
      min.avoid_costume = 4;  // rolling 4 must wrap to 0
      const RollResult r = RollRandomCostumeAndVariant(
          min, [](uint8_t) { return CostumeMeta{}; }, [&]() {
            ++draws;
            return 4u;
          });
      CHECK(r.costume == 0u && r.variant == 0u);
      CHECK(draws == 1u);
    }
    {
      // actual_count == 1 with avoid_costume == 0 still returns 0 with 0 RNG draws.
      uint32_t draws = 0;
      RollInput min;
      min.character = 1;
      min.actual_count = 1;
      min.retail_max = 1;
      min.avoid_costume = 0;
      const RollResult r = RollRandomCostumeAndVariant(
          min, [](uint8_t) { return CostumeMeta{}; }, [&]() {
            ++draws;
            return 0u;
          });
      CHECK(r.costume == 0u && r.variant == 0u);
      CHECK(draws == 0u);
    }

    // 5f. Degenerate actual_count == 0 never divides by zero or draws; actual_count == 255 caps at 254.
    {
      uint32_t draws = 0;
      RollInput zin;
      zin.character = 5;
      zin.actual_count = 0;
      const RollResult r = RollRandomCostumeAndVariant(
          zin, [](uint8_t) { return CostumeMeta{}; }, [&]() {
            ++draws;
            return 7u;
          });
      CHECK(r.costume == 0u && r.variant == 0u && draws == 0u);
    }
    {
      RollInput cap_in;
      cap_in.character = 1;
      cap_in.actual_count = 255;
      const RollResult r = RollRandomCostumeAndVariant(
          cap_in, [](uint8_t) { return CostumeMeta{}; }, []() { return 254u; });
      CHECK(r.costume < kMaxRealCostumes && r.costume != kRandomCostumeSentinel);
    }
  }

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
