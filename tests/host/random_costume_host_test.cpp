// Host test for the RANDOM costume's rules (src/doa4_random_costume.h). Built and run by run_random_costume_test.bat.
//
// The contract:
// - offline, or online with no swimsuits or the same import on both sides, the pool is the count the game read;
// - in a mixed session (one side imported swimsuits, or the two imports differ) both players draw from her costumes
//   before the swimsuits (table maximum less her swimsuits), never more than the count; a character without swimsuits
//   keeps the count; the pool is never 0;
// - UniformBelow(n) gives every value in [0, n) the same odds: draws at or past the largest multiple of n below 2^31 are
//   drawn again; a draw function's top bit is ignored.
// - B2 (fair Random fighter in DOA ONLINE rooms): SiteOf names the character deal (return 0x82523468 on the deck
//   0x82E76278) and the costume draw (kDrawReturn on kCostumeBag) only when both values match; ActionFor keeps every deal
//   outside a room except the costume draw (the game's draws), and inside a room gives the fair fighter and the host
//   draws for the costume; FairCharacterIndex is UniformBelow(pickable): no draw for 0 or 1, rejection at 2^31 - 8 for
//   24, even odds over 23.

#include "../../src/doa4_random_costume.h"

#include <array>
#include <cstdio>
#include <random>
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

using namespace doa4::random_costume;

int main() {
  {  // who draws without the swimsuits: in a mixed session both players, whoever holds the import (the user, 2026-11-11)
    CHECK(!SuitsOff(false, 0) && !SuitsOff(false, 1));  // offline, or a session without a mixed import: nobody
    CHECK(SuitsOff(true, 0) && SuitsOff(true, 1));      // mixed: the host and the joiner
    CHECK(!SuitsOff(true, 2) && !SuitsOff(true, 7));    // a row past the two players
  }
  {  // the pool (Tina: 5 costumes, 4 swimsuits, table maximum 9)
    CHECK(Pool(9, 9, 4, false) == 9);   // swimsuits on: all of them
    CHECK(Pool(9, 9, 4, true) == 5);    // swimsuits off: her 5, not 9 and not 4
    CHECK(Pool(3, 9, 4, true) == 3);    // fewer unlocked than her 5: the count stays
    CHECK(Pool(6, 6, 0, true) == 6);    // no swimsuits for her: the count
    CHECK(Pool(0, 9, 4, false) == 1);   // never 0
    CHECK(Pool(9, 4, 4, true) == 1);    // a table with nothing before the swimsuits: 1, never 0
  }
  {  // rejection: a draw at the limit is drawn again; one just below it is kept
    const uint32_t n = 9;
    const uint32_t limit = 0x80000000u - 0x80000000u % n;
    std::vector<uint32_t> seq = {limit, limit + 1, 5};  // limit + 1 = 0x7FFFFFFF (2^31 % 9 == 2): both rejected
    size_t i = 0;
    CHECK(UniformBelow(n, [&] { return seq[i++]; }) == 5 && i == 3);
    seq = {limit - 1};
    i = 0;
    CHECK(UniformBelow(n, [&] { return seq[i++]; }) == (limit - 1) % n && i == 1);
    seq = {0x80000000u | 7u};  // the top bit is ignored
    i = 0;
    CHECK(UniformBelow(n, [&] { return seq[i++]; }) == 7);
    CHECK(UniformBelow(1, [] { return 12345u; }) == 0);
    CHECK(UniformBelow(0, [] { return 12345u; }) == 0);
  }
  {  // evenness: 900,000 draws over 9 and over 17 (counts 20 cards do not divide); each value within 1.5 % of its share
    uint64_t s = 0x9E3779B97F4A7C15ull;
    auto next = [&] {
      s ^= s >> 12;
      s ^= s << 25;
      s ^= s >> 27;
      return uint32_t((s * 0x2545F4914F6CDD1Dull) >> 33);
    };
    for (uint32_t n : {9u, 17u}) {
      std::array<uint32_t, 17> hits{};
      const uint32_t draws = 900000;
      for (uint32_t k = 0; k < draws; ++k) ++hits[UniformBelow(n, next)];
      const double share = double(draws) / n;
      bool even = true;
      for (uint32_t v = 0; v < n; ++v) even = even && hits[v] > share * 0.985 && hits[v] < share * 1.015;
      CHECK(even);
    }
  }
  {  // B2: which deal a sub_825211D0 call is: the return address AND the bag decide, each one alone never does
    CHECK(SiteOf(0x82523468u, 0x82E76278u) == DealSite::kCharacter);
    CHECK(SiteOf(0x8252352Cu, 0x82E7628Cu) == DealSite::kCostume);
    CHECK(SiteOf(0x82523468u, 0x82E7628Cu) == DealSite::kNone);  // the character deal's return, the costume bag
    CHECK(SiteOf(0x8252352Cu, 0x82E76278u) == DealSite::kNone);  // the costume draw's return, the character deck
    CHECK(SiteOf(0x82538380u, 0x82E76374u) == DealSite::kNone);  // another deal of the game
    CHECK(SiteOf(0u, 0u) == DealSite::kNone);
  }
  {  // B2: what the hook does at each site, inside (retail_only) and outside a DOA ONLINE room
    CHECK(ActionFor(DealSite::kNone, false) == DealAction::kKeep);
    CHECK(ActionFor(DealSite::kNone, true) == DealAction::kKeep);
    CHECK(ActionFor(DealSite::kCharacter, false) == DealAction::kKeep);
    CHECK(ActionFor(DealSite::kCharacter, true) == DealAction::kFairCharacter);
    CHECK(ActionFor(DealSite::kCostume, false) == DealAction::kCostumeGameDraws);
    CHECK(ActionFor(DealSite::kCostume, true) == DealAction::kCostumeHostDraws);
  }
  {  // B2: the fair fighter index: nothing drawn for 0 or 1 pickable rows
    int calls = 0;
    const auto counted = [&calls] {
      ++calls;
      return uint32_t(3);
    };
    CHECK(FairCharacterIndex(0, counted) == 0 && calls == 0);
    CHECK(FairCharacterIndex(1, counted) == 0 && calls == 0);
  }
  {  // B2: 24 pickable: 2^31 % 24 == 8, so 0x7FFFFFFF (>= 2^31 - 8) is drawn again; 29 % 24 == 5 (not 0x7FFFFFFF % 24 == 7)
    std::vector<uint32_t> seq = {0x7FFFFFFFu, 29u};
    size_t i = 0;
    CHECK(FairCharacterIndex(24, [&] { return seq[i++]; }) == 5 && i == 2);
    seq = {5u};
    i = 0;
    CHECK(FairCharacterIndex(24, [&] { return seq[i++]; }) == 5 && i == 1);
  }
  {  // B2: the odds: std::mt19937 seeded 1 (its raw 32-bit gen() passed straight in: UniformBelow masks to 31 bits),
     // 230,000 rolls over 23 pickable rows; every index within [9,500, 10,500] of its expected 10,000
    std::mt19937 gen(1);
    std::array<uint32_t, 23> hits{};
    for (uint32_t k = 0; k < 230000; ++k) {
      const uint32_t index = FairCharacterIndex(23, [&gen] { return uint32_t(gen()); });
      if (index < hits.size()) ++hits[index];
    }
    bool even = true;
    for (const uint32_t h : hits) even = even && h >= 9500 && h <= 10500;
    CHECK(even);
  }
  {  // Christie (20), Kokoro (10), Lisa (15) DOAX2 swimwear cap: exact 30% DOAX2 / 70% non-DOAX2 when raw DOAX2 > 30%.
    CHECK(IsDoax2CappedCharacter(10u));
    CHECK(IsDoax2CappedCharacter(15u));
    CHECK(IsDoax2CappedCharacter(20u));
    CHECK(!IsDoax2CappedCharacter(1u));   // Tina
    CHECK(!IsDoax2CappedCharacter(5u));   // Kasumi
    CHECK(!IsDoax2CappedCharacter(7u));   // Helena
    CHECK(!IsDoax2CappedCharacter(12u));  // Leifang
    CHECK(!IsDoax2CappedCharacter(13u));  // Ayane
    CHECK(!IsDoax2CappedCharacter(21u));  // Hitomi

    // Exhaustive period verification for Lisa (5 non-DOAX2 + 13 DOAX2), Kokoro (9 + 13), Christie (10 + 13).
    for (const auto& [ch, n_other, n_doax2] :
         std::array<std::array<uint32_t, 3>, 3>{{{15u, 5u, 13u}, {10u, 9u, 13u}, {20u, 10u, 13u}}}) {
      const uint32_t count = n_other + n_doax2;
      const uint32_t total_w = kDoax2CapDen * n_other * n_doax2;
      std::vector<uint32_t> hits(count, 0u);
      uint32_t doax2_hits = 0u;
      for (uint32_t r = 0u; r < total_w; ++r) {
        const uint32_t idx = PickWeightedIndex(
            uint8_t(ch), count, [&](uint32_t i) { return i >= n_other; }, [&] { return r; });
        CHECK(idx < count);
        ++hits[idx];
        if (idx >= n_other) ++doax2_hits;
      }
      // Exact 30% DOAX2, 70% non-DOAX2, uniform within each group.
      CHECK(doax2_hits * kDoax2CapDen == total_w * kDoax2CapNum);
      for (uint32_t i = 0u; i < n_other; ++i) CHECK(hits[i] == (kDoax2CapDen - kDoax2CapNum) * n_doax2);
      for (uint32_t i = n_other; i < count; ++i) CHECK(hits[i] == kDoax2CapNum * n_other);
    }

    // Non-capped character (Kasumi 5) stays strictly uniform even if >30% DOAX2.
    {
      std::array<uint32_t, 18> hits{};
      for (uint32_t r = 0u; r < 18u; ++r) {
        const uint32_t idx = PickWeightedIndex(5u, 18u, [](uint32_t i) { return i >= 5u; }, [&] { return r; });
        ++hits[idx];
      }
      for (uint32_t h : hits) CHECK(h == 1u);
    }

    // Capped character with raw DOAX2 <= 30% (10 non-DOAX2 + 2 DOAX2 = 16.7%) is NOT inflated — stays uniform.
    {
      std::array<uint32_t, 12> hits{};
      for (uint32_t r = 0u; r < 12u; ++r) {
        const uint32_t idx = PickWeightedIndex(15u, 12u, [](uint32_t i) { return i >= 10u; }, [&] { return r; });
        ++hits[idx];
      }
      for (uint32_t h : hits) CHECK(h == 1u);
    }

    // DOAX2-only pool (e.g. DOAX2 costume set filter): stays strictly uniform across all 13 DOAX2 slots.
    {
      std::array<uint32_t, 13> hits{};
      for (uint32_t r = 0u; r < 13u; ++r) {
        const uint32_t idx = PickWeightedIndex(15u, 13u, [](uint32_t) { return true; }, [&] { return r; });
        ++hits[idx];
      }
      for (uint32_t h : hits) CHECK(h == 1u);
    }

    // Mirror-match avoidance (`avoid_idx = 4`, last DOA4 costume on Lisa): never returns 4, remaining 4 DOA4 = 70%, 13 DOAX2 = 30%.
    {
      const uint32_t total_w = kDoax2CapDen * 4u * 13u;
      std::array<uint32_t, 18> hits{};
      uint32_t doax2_hits = 0u;
      for (uint32_t r = 0u; r < total_w; ++r) {
        const uint32_t idx = PickWeightedIndex(15u, 18u, [](uint32_t i) { return i >= 5u; }, [&] { return r; }, 4u);
        CHECK(idx != 4u);
        ++hits[idx];
        if (idx >= 5u) ++doax2_hits;
      }
      CHECK(hits[4] == 0u);
      CHECK(doax2_hits * 10u == total_w * 3u);
      for (uint32_t i = 0u; i < 4u; ++i) CHECK(hits[i] == 7u * 13u);
      for (uint32_t i = 5u; i < 18u; ++i) CHECK(hits[i] == 3u * 4u);
    }
  }
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
