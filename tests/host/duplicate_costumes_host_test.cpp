// Host test for src/doa4_duplicate_costumes.{h,cpp} and its interaction with rpo::catalog COS. 1 fallback.
// Built standalone with clang-cl (Windows) or clang++/g++ (Linux); no SDK or game files needed.
#include "../../src/doa4_duplicate_costumes.h"
#include "../../src/retail/rpo_catalog.h"

#include <cstdio>
#include <set>
#include <string>
#include <tuple>
#include <vector>

namespace {

int g_checks = 0;
int g_fails = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_fails;
    std::printf("FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(x) Check((x), #x, __LINE__)

doa4::library::CheckedOutfit MakeOutfit(const char* source, int character, const char* label) {
  doa4::library::CheckedOutfit co;
  co.outfit.source = source;
  co.outfit.character = character;
  co.outfit.label = label;
  return co;
}

bool Contains(const std::vector<doa4::library::CheckedOutfit>& v, const char* source, int character,
              const char* label) {
  for (const auto& co : v) {
    if (co.outfit.source == source && co.outfit.character == character && co.outfit.label == label) {
      return true;
    }
  }
  return false;
}

void TestTableIntegrity() {
  const auto rules = doa4::duplicate_costumes::Rules();
  CHECK(rules.size() == 68);

  int doa2u_count = 0;
  int doa3_doa4_owned = 0;
  int doa3_doa2u_owned = 0;
  std::set<std::tuple<std::string, int, std::string>> seen;

  for (const auto& r : rules) {
    const std::string src(r.source);
    const std::string lbl(r.label);
    const std::string own(r.owner_doa2u_label);
    CHECK(src == "doa2u" || src == "doa3");
    CHECK(r.character >= 0 && r.character < 25);
    CHECK(!lbl.empty());
    CHECK(seen.insert({src, r.character, lbl}).second);
    if (src == "doa2u") {
      ++doa2u_count;
      CHECK(own.empty());
    } else {
      if (own.empty()) {
        ++doa3_doa4_owned;
      } else {
        ++doa3_doa2u_owned;
      }
    }
  }
  CHECK(doa2u_count == 34);
  CHECK(doa3_doa4_owned == 20);
  CHECK(doa3_doa2u_owned == 14);

  // Explicitly kept borderline outfits must NOT appear in Rules().
  CHECK(!seen.count({"doa3", 4, "ryu00"}));
  CHECK(!seen.count({"doa2u", 7, "hel09"}));
  CHECK(!seen.count({"doa3", 8, "bay01"}));
}

void TestLatchSemantics() {
  namespace dc = doa4::duplicate_costumes;
  using PK = doa4::colour_costumes::ProcessKind;

  dc::ResetForTest();
  CHECK(!dc::Running());
  CHECK(dc::LatchValue(PK::kLobby, true));
  CHECK(!dc::LatchValue(PK::kLobby, false));
  CHECK(!dc::LatchValue(PK::kMatch, true));
  CHECK(!dc::LatchValue(PK::kMatch, false));

  dc::Latch(true);
  CHECK(dc::Running());
  dc::Latch(false);  // first call wins
  CHECK(dc::Running());

  dc::ResetForTest();
  CHECK(!dc::Running());
  dc::Latch(false);
  CHECK(!dc::Running());
  dc::Latch(true);  // first call wins
  CHECK(!dc::Running());

  dc::ResetForTest();
}

void TestFilterFullDoa2uAndDoa3() {
  namespace dc = doa4::duplicate_costumes;
  std::vector<doa4::library::CheckedOutfit> outfits;

  // Kept outfits interspersed before, between, and after duplicates to verify relative order.
  outfits.push_back(MakeOutfit("doa2u", 0, "zac00"));
  outfits.push_back(MakeOutfit("doa2u", 5, "kas02"));
  outfits.push_back(MakeOutfit("doa2u", 7, "hel09"));  // explicitly kept borderline
  outfits.push_back(MakeOutfit("doa3", 0, "zac00"));
  outfits.push_back(MakeOutfit("doa3", 4, "ryu00"));   // explicitly kept borderline
  outfits.push_back(MakeOutfit("doa3", 5, "kas06"));
  outfits.push_back(MakeOutfit("doa3", 8, "bay01"));   // explicitly kept borderline

  // Add all 14 owning DOA2U outfits required by DOA2U-owned DOA3 duplicates.
  std::set<std::pair<int, std::string>> owners_added;
  for (const auto& r : dc::Rules()) {
    if (r.owner_doa2u_label[0] != '\0') {
      if (owners_added.insert({r.character, r.owner_doa2u_label}).second) {
        outfits.push_back(MakeOutfit("doa2u", r.character, r.owner_doa2u_label));
      }
    }
  }
  CHECK(owners_added.size() == 14);

  // Add all 68 duplicate outfits.
  for (const auto& r : dc::Rules()) {
    outfits.push_back(MakeOutfit(r.source, r.character, r.label));
  }

  const size_t expected_kept = 7 + 14;
  const std::vector<std::string> hidden = dc::FilterOutfits(outfits);
  CHECK(hidden.size() == 68);
  CHECK(outfits.size() == expected_kept);

  // Verify order of the first 7 kept outfits is preserved intact.
  CHECK(outfits[0].outfit.source == "doa2u" && outfits[0].outfit.label == "zac00");
  CHECK(outfits[1].outfit.source == "doa2u" && outfits[1].outfit.label == "kas02");
  CHECK(outfits[2].outfit.source == "doa2u" && outfits[2].outfit.label == "hel09");
  CHECK(outfits[3].outfit.source == "doa3" && outfits[3].outfit.label == "zac00");
  CHECK(outfits[4].outfit.source == "doa3" && outfits[4].outfit.label == "ryu00");
  CHECK(outfits[5].outfit.source == "doa3" && outfits[5].outfit.label == "kas06");
  CHECK(outfits[6].outfit.source == "doa3" && outfits[6].outfit.label == "bay01");

  // None of the 68 duplicate outfits remain.
  for (const auto& r : dc::Rules()) {
    CHECK(!Contains(outfits, r.source, r.character, r.label));
  }
  // All 14 owning DOA2U outfits remain.
  for (const auto& [ch, lbl] : owners_added) {
    CHECK(Contains(outfits, "doa2u", ch, lbl.c_str()));
  }
}

void TestDoa3OnlyKeepsDoa2uOwned() {
  namespace dc = doa4::duplicate_costumes;
  std::vector<doa4::library::CheckedOutfit> outfits;
  for (const auto& r : dc::Rules()) {
    if (std::string(r.source) == "doa3") {
      outfits.push_back(MakeOutfit(r.source, r.character, r.label));
    }
  }
  CHECK(outfits.size() == 34);

  const std::vector<std::string> hidden = dc::FilterOutfits(outfits);
  CHECK(hidden.size() == 20);
  CHECK(outfits.size() == 14);

  // Every DOA2U-owned DOA3 outfit must survive when DOA2U is not installed.
  CHECK(Contains(outfits, "doa3", 1, "tin00"));
  CHECK(Contains(outfits, "doa3", 7, "hik00"));
  CHECK(Contains(outfits, "doa3", 7, "hik02"));
  CHECK(Contains(outfits, "doa3", 8, "bay02"));
  CHECK(Contains(outfits, "doa3", 12, "lei04"));
  CHECK(Contains(outfits, "doa3", 12, "lei06"));
  CHECK(Contains(outfits, "doa3", 13, "aya00"));
  CHECK(Contains(outfits, "doa3", 13, "aya01"));
  CHECK(Contains(outfits, "doa3", 13, "aya03"));
  CHECK(Contains(outfits, "doa3", 21, "kor02"));
  CHECK(Contains(outfits, "doa3", 21, "kor04"));
  CHECK(Contains(outfits, "doa3", 21, "kor09"));
  CHECK(Contains(outfits, "doa3", 21, "kor10"));
  CHECK(Contains(outfits, "doa3", 21, "kor11"));
}

void TestPartialDoa2uOwnership() {
  namespace dc = doa4::duplicate_costumes;
  std::vector<doa4::library::CheckedOutfit> outfits;
  outfits.push_back(MakeOutfit("doa2u", 7, "hel01"));  // owns doa3/hik00
  // Deliberately omit doa2u/hel03 (owner of doa3/hik02)
  outfits.push_back(MakeOutfit("doa3", 7, "hik00"));
  outfits.push_back(MakeOutfit("doa3", 7, "hik02"));

  const std::vector<std::string> hidden = dc::FilterOutfits(outfits);
  CHECK(hidden.size() == 1);
  CHECK(hidden[0] == "doa3/hik00");
  CHECK(Contains(outfits, "doa2u", 7, "hel01"));
  CHECK(!Contains(outfits, "doa3", 7, "hik00"));
  CHECK(Contains(outfits, "doa3", 7, "hik02"));
}

void TestOtherSourcesAndCharMismatchUntouched() {
  namespace dc = doa4::duplicate_costumes;
  std::vector<doa4::library::CheckedOutfit> outfits;
  outfits.push_back(MakeOutfit("custom", 5, "kas00"));
  outfits.push_back(MakeOutfit("doa2u", 13, "kas00"));  // wrong charId for kas00
  outfits.push_back(MakeOutfit("doa3", 5, "tin00"));    // wrong charId for tin00

  const std::vector<std::string> hidden = dc::FilterOutfits(outfits);
  CHECK(hidden.empty());
  CHECK(outfits.size() == 3);
}

void TestRealLoadOrderBeforeOwners() {
  // Regression test for real lib::Load() ordering: removed DOA2U duplicates (e.g. doa2u/zac02)
  // appear BEFORE all 14 DOA2U owner outfits, followed by all DOA3 outfits. Moving owners leftward
  // during compaction must NEVER invalidate the DOA2U-present lookup set (SSO or heap labels).
  namespace dc = doa4::duplicate_costumes;
  std::vector<doa4::library::CheckedOutfit> outfits;

  // All 34 DOA2U duplicates FIRST (matching char 0 zac02 preceding char 1..21 owners).
  for (const auto& r : dc::Rules()) {
    if (std::string(r.source) == "doa2u") {
      outfits.push_back(MakeOutfit(r.source, r.character, r.label));
    }
  }
  // Then all 14 owning DOA2U outfits (every single one shifts leftward during compaction).
  std::set<std::pair<int, std::string>> owners;
  for (const auto& r : dc::Rules()) {
    if (r.owner_doa2u_label[0] != '\0') {
      if (owners.insert({r.character, r.owner_doa2u_label}).second) {
        outfits.push_back(MakeOutfit("doa2u", r.character, r.owner_doa2u_label));
      }
    }
  }
  // Then a non-SSO (>16-char) kept DOA2U outfit to also exercise heap-allocated labels.
  outfits.push_back(MakeOutfit("doa2u", 5, "very_long_custom_label_beyond_sso"));
  // Then all 34 DOA3 duplicate outfits.
  for (const auto& r : dc::Rules()) {
    if (std::string(r.source) == "doa3") {
      outfits.push_back(MakeOutfit(r.source, r.character, r.label));
    }
  }

  const std::vector<std::string> hidden = dc::FilterOutfits(outfits);
  CHECK(hidden.size() == 68);
  CHECK(outfits.size() == 15);  // 14 owners + 1 long kept outfit
  CHECK(Contains(outfits, "doa2u", 5, "very_long_custom_label_beyond_sso"));
  for (const auto& r : dc::Rules()) {
    CHECK(!Contains(outfits, r.source, r.character, r.label));
  }
}

void TestOnlineCatalogFillIn() {
  namespace cat = doa4::rpo::catalog;

  // Peer has Hide Duplicate Costumes OFF: advertises single-variant doa2u/kas00 (costume 7, model 10)
  // and multi-variant doa2u/kas04 (costume 8, first_model 11, U=4, R=4 -> models 11..26).
  cat::CatalogEntry peer_dup_single;
  peer_dup_single.character = 5;  // Kasumi
  peer_dup_single.kind = cat::EntryKind::kCustomAppended;
  peer_dup_single.costume_index = 7;
  peer_dup_single.first_model = 10;
  peer_dup_single.underwear = 1;
  peer_dup_single.rows = 1;
  peer_dup_single.identity.fill(0xAB);

  cat::CatalogEntry peer_dup_multi;
  peer_dup_multi.character = 5;  // Kasumi
  peer_dup_multi.kind = cat::EntryKind::kCustomAppended;
  peer_dup_multi.costume_index = 8;
  peer_dup_multi.first_model = 11;
  peer_dup_multi.underwear = 4;
  peer_dup_multi.rows = 4;
  peer_dup_multi.default_row = 1;
  peer_dup_multi.identity.fill(0xCD);

  cat::Catalog peer_cat;
  peer_cat.entries.push_back(peer_dup_single);
  peer_cat.entries.push_back(peer_dup_multi);

  // Local player has Hide Duplicate Costumes ON: both hidden outfits were filtered out before lib::Order(),
  // so local catalog does not contain either identity.
  cat::Catalog local_cat;
  cat::LocalStartupFacts facts;
  facts.retail_max[5] = 7;
  facts.retail_first_model[5] = 0;  // Kasumi COS. 1 model index
  facts.image_records[5] = 7;
  const cat::LocalIndex local_idx = cat::BuildLocalIndex(local_cat, facts);

  const cat::ResolvedPick by_model = cat::ResolveRemoteModel(local_idx, &peer_cat, 5, 10);
  CHECK(by_model.model == 0);
  CHECK(by_model.is_non_retail);
  CHECK(by_model.used_fill_in);

  const auto by_costume = cat::ResolveRemoteCostume(local_idx, &peer_cat, 5, 7, 0);
  CHECK(by_costume.has_value());
  if (by_costume) {
    CHECK(by_costume->model == 0);
    CHECK(by_costume->is_non_retail);
    CHECK(by_costume->used_fill_in);
  }

  // Multi-variant duplicate: both variant 0 (model 11) and variant 15 (model 26) resolve to COS. 1.
  for (uint8_t variant : {uint8_t(0), uint8_t(15)}) {
    const cat::ResolvedPick mv_model = cat::ResolveRemoteModel(local_idx, &peer_cat, 5, uint8_t(11 + variant));
    CHECK(mv_model.model == 0);
    CHECK(mv_model.is_non_retail);
    CHECK(mv_model.used_fill_in);

    const auto mv_cos = cat::ResolveRemoteCostume(local_idx, &peer_cat, 5, 8, variant);
    CHECK(mv_cos.has_value());
    if (mv_cos) {
      CHECK(mv_cos->model == 0);
      CHECK(mv_cos->is_non_retail);
      CHECK(mv_cos->used_fill_in);
    }
  }
}

}  // namespace

int main() {
  TestTableIntegrity();
  TestLatchSemantics();
  TestFilterFullDoa2uAndDoa3();
  TestDoa3OnlyKeepsDoa2uOwned();
  TestPartialDoa2uOwnership();
  TestOtherSourcesAndCharMismatchUntouched();
  TestRealLoadOrderBeforeOwners();
  TestOnlineCatalogFillIn();

  if (g_fails == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_fails);
  return 1;
}
