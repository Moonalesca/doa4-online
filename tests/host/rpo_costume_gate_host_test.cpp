// Host test for the DOA ONLINE costume gate (src/retail/rpo_costume_gate.h; real online plan Task 21, rulings
// R252-R257). Built and run by run_rpo_costume_gate_test.bat. Pure: no file, no socket, no thread.
//
// Every table here is made up (the bytes are counted, never the game's). Part 0 reads the process-wide state BEFORE any
// reset, so the production initial values are checked and not the test seam's (ResetForTest). Then the plan's Step 1
// list for this runner, each with a fixture on which the likeliest wrong version differs:
// - the room flag: false at start, true after OnRoomEntered, false after OnRoomLeft, true at a second entry;
// - TakeOverlay: true once after the first entry, false on the next call and after a second entry;
// - CaptureRetailMax: 28 bytes copied byte for byte with count 28; empty and 65 bytes give no value; 64 is the edge;
// - ClampCount: 12 against 8 is 8, 5 stays 5, 0 stays 0, a character at count gives 0 (and per-character maxima that
//   differ, so a clamp that reads the wrong entry is seen);
// - ApplyRow: gate off: the row equals the fake raise's output and raise ran once on the row; gate on: raise never ran
//   and 12, 5, 0 against 8, 8, 8 becomes 8, 5, 0;
// - RandomPool (R255): the clamp, at least 1;
// - RedirectLoad (rule (b), R253): a custom model with an Applied record gives the recorded retail model; without one
//   (or a record without `before`) the character's first retail model; a retail model unchanged; and the same model on
//   two PCs whose installs differ for the same costume index.
// - B2 HostDraw31: 10,000 draws below 2^31 (the first draws of the process: the OS seed), the first 16 of them not a
//   default-seeded std::mt19937's (fix round 1, I1); SeedHostDrawForTest(7) twice
//   gives the same 16 draws, seed 8 other ones; seed 7 then one draw then 15 more is the seed-7 sequence (no reseed on a
//   later call); ResetForTest between them changes nothing.

#include "../../src/retail/rpo_costume_gate.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <random>
#include <span>
#include <string_view>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace gate = doa4::rpo::gate;
using doa4::costumes::Applied;

// ---- part 0: the production initial values (no reset has run) ----
static void InitialValues() {
  CHECK(!gate::RetailOnly());
  CHECK(!gate::TakeOverlay());
  CHECK(!gate::RetailMaxCaptured() && gate::CapturedRetailMax() == nullptr);
  CHECK(gate::CapturedLoadFacts() == nullptr);
  gate::OnRoomLeft();  // a leave with no room: still off
  CHECK(!gate::RetailOnly());
}

// ---- B2: the host generator (HostDraw31; SeedHostDrawForTest is the seam) ----
// Order matters: the range check is the process's first HostDraw31 (it may take the OS seed); the seed-7 / seed-8
// checks come after it; the generator is never touched by ResetForTest.
static std::array<uint32_t, 16> Draws16() {
  std::array<uint32_t, 16> d{};
  for (uint32_t& v : d) v = gate::HostDraw31();
  return d;
}

static void HostDraws() {
  // The production first-use seed: the first draws a process takes (no SeedHostDrawForTest before them) are NOT those
  // of a default-seeded std::mt19937 (masked to 31 bits as HostDraw31 masks), i.e. the first call did seed the engine.
  // This cannot catch a FIXED non-default seed (the same draws in every process would pass): that needs a second
  // process to compare with.
  std::mt19937 default_engine;
  bool below = true;
  bool first16_default = true;
  for (int k = 0; k < 10000; ++k) {
    const uint32_t v = gate::HostDraw31();
    below = below && v < 0x80000000u;
    if (k < 16) first16_default = first16_default && v == (uint32_t(default_engine()) & 0x7FFFFFFFu);
  }
  CHECK(below);              // 31 bits: the top bit always 0
  CHECK(!first16_default);   // seeded at first use, not the engine's default seed
  gate::SeedHostDrawForTest(7);
  const std::array<uint32_t, 16> seven = Draws16();
  gate::SeedHostDrawForTest(7);
  CHECK(Draws16() == seven);  // the same seed, the same 16 draws
  gate::SeedHostDrawForTest(8);
  CHECK(Draws16() != seven);  // another seed, other draws
  {  // seed 7, one draw, then 15 more: the seed-7 sequence (a later call never reseeds)
    gate::SeedHostDrawForTest(7);
    std::array<uint32_t, 16> d{};
    d[0] = gate::HostDraw31();
    for (size_t k = 1; k < d.size(); ++k) d[k] = gate::HostDraw31();
    CHECK(d == seven);
  }
  {  // ResetForTest leaves the generator alone: seed 7, one draw, a reset, then 15 more: still the seed-7 sequence
    gate::SeedHostDrawForTest(7);
    std::array<uint32_t, 16> d{};
    d[0] = gate::HostDraw31();
    gate::ResetForTest();
    for (size_t k = 1; k < d.size(); ++k) d[k] = gate::HostDraw31();
    CHECK(d == seven);
  }
}

// ---- the room flag and the overlay ----
static void RoomFlag() {
  gate::ResetForTest();
  CHECK(!gate::RetailOnly());
  gate::OnRoomEntered();
  CHECK(gate::RetailOnly());
  gate::OnRoomLeft();
  CHECK(!gate::RetailOnly());
  gate::OnRoomEntered();
  CHECK(gate::RetailOnly());
  gate::OnRoomEntered();  // entered again without a leave (a second create): still on
  CHECK(gate::RetailOnly());
  gate::OnRoomLeft();
  CHECK(!gate::RetailOnly());
  gate::OnRoomLeft();  // a second leave: still off
  CHECK(!gate::RetailOnly());
}

static void Overlay() {
  gate::ResetForTest();
  CHECK(!gate::TakeOverlay());  // nothing entered yet
  gate::OnRoomEntered();
  CHECK(gate::TakeOverlay());   // once after the first entry
  CHECK(!gate::TakeOverlay());  // not on the next call
  gate::OnRoomLeft();
  CHECK(!gate::TakeOverlay());
  gate::OnRoomEntered();        // a second entry: not again
  CHECK(!gate::TakeOverlay());
  gate::OnRoomLeft();
  gate::OnRoomEntered();
  CHECK(!gate::TakeOverlay());
  // two entries before the first take: still one overlay
  gate::ResetForTest();
  gate::OnRoomEntered();
  gate::OnRoomLeft();
  gate::OnRoomEntered();
  CHECK(gate::TakeOverlay());
  CHECK(!gate::TakeOverlay());
  // fix round 2 (review F7): a first entry undone before the take (an undelivered create or join) shows nothing with
  // no room behind it; the overlay stays owed and shows at the next room actually entered, once
  gate::ResetForTest();
  gate::OnRoomEntered();
  gate::OnRoomLeft();
  CHECK(!gate::TakeOverlay());
  CHECK(!gate::TakeOverlay());
  gate::OnRoomEntered();
  CHECK(gate::TakeOverlay());
  CHECK(!gate::TakeOverlay());
  CHECK(gate::kOverlayMs == 8000);
  CHECK(std::string_view(gate::kOverlayText) == "DOA ONLINE: retail costumes only in this version");
  CHECK(std::string_view(gate::kNoTablesText) == "DOA ONLINE is offline: costume tables could not be read.");
}

// ---- the capture ----
static void Capture() {
  gate::ResetForTest();
  std::array<uint8_t, 65> bytes{};
  for (size_t i = 0; i < bytes.size(); ++i) bytes[i] = uint8_t(3 + (i * 7) % 13);  // made up
  {  // 28 bytes (the recon's distance from kMax to kLength), copied byte for byte
    const std::optional<gate::RetailMax> m = gate::CaptureRetailMax(std::span<const uint8_t>(bytes.data(), 28));
    CHECK(m && m->count == 28);
    bool same = m.has_value();
    for (size_t i = 0; m && i < 28; ++i) same = same && m->by_character[i] == bytes[i];
    CHECK(same);
    bool zero_after = m.has_value();
    for (size_t i = 28; m && i < gate::kMaxCharacters; ++i) zero_after = zero_after && m->by_character[i] == 0;
    CHECK(zero_after);
  }
  CHECK(!gate::CaptureRetailMax(std::span<const uint8_t>()).has_value());
  CHECK(!gate::CaptureRetailMax(std::span<const uint8_t>(bytes.data(), 65)).has_value());
  {
    const std::optional<gate::RetailMax> m = gate::CaptureRetailMax(std::span<const uint8_t>(bytes.data(), 64));
    CHECK(m && m->count == 64 && m->by_character[63] == bytes[63]);
  }
  {
    const std::optional<gate::RetailMax> m = gate::CaptureRetailMax(std::span<const uint8_t>(bytes.data(), 1));
    CHECK(m && m->count == 1 && m->by_character[0] == bytes[0] && m->by_character[1] == 0);
  }
  // stored and read back
  CHECK(!gate::RetailMaxCaptured() && gate::CapturedRetailMax() == nullptr);
  gate::SetRetailMax(gate::CaptureRetailMax(std::span<const uint8_t>(bytes.data(), 25)));
  CHECK(gate::RetailMaxCaptured());
  const gate::RetailMax* got = gate::CapturedRetailMax();
  CHECK(got != nullptr && got->count == 25 && got->by_character[24] == bytes[24] && got->by_character[3] == bytes[3]);
  gate::SetRetailMax(std::nullopt);
  CHECK(!gate::RetailMaxCaptured() && gate::CapturedRetailMax() == nullptr);
}

static gate::RetailMax MaxOf(const std::vector<uint8_t>& v) {
  gate::RetailMax m;
  for (size_t i = 0; i < v.size(); ++i) m.by_character[i] = v[i];
  m.count = uint8_t(v.size());
  return m;
}

// ---- the clamp ----
static void Clamp() {
  const gate::RetailMax m = MaxOf({8, 8, 8, 3, 6});
  CHECK(gate::ClampCount(0, 12, m) == 8);
  CHECK(gate::ClampCount(1, 5, m) == 5);
  CHECK(gate::ClampCount(2, 0, m) == 0);
  CHECK(gate::ClampCount(2, 8, m) == 8);  // at the maximum: kept
  CHECK(gate::ClampCount(3, 5, m) == 3);  // her own maximum, not another's
  CHECK(gate::ClampCount(4, 7, m) == 6);
  CHECK(gate::ClampCount(5, 5, m) == 0);  // at count: 0 (by_character[5] holds 0 anyway)
  {  // a character at count gives 0 even where the array still holds a value past it
    gate::RetailMax odd = m;
    odd.by_character[5] = 9;
    CHECK(gate::ClampCount(5, 5, odd) == 0 && gate::ClampCount(4, 5, odd) == 5);
  }
  CHECK(gate::ClampCount(63, 5, m) == 0);
  CHECK(gate::ClampCount(200, 5, m) == 0);  // past the array: 0, no read past it
  const gate::RetailMax full = MaxOf(std::vector<uint8_t>(64, 4));
  CHECK(gate::ClampCount(63, 9, full) == 4);
}

// ---- the count-copy rule ----
static void Row() {
  {  // gate off: today's raise and nothing else
    std::vector<uint8_t> row = {12, 5, 0};
    int calls = 0;
    const uint8_t* seen = nullptr;
    size_t seen_size = 0;
    gate::ApplyRow(row, MaxOf({8, 8, 8}), false, [&](std::span<uint8_t> r) {
      ++calls;
      seen = r.data();
      seen_size = r.size();
      for (uint8_t& v : r) v = uint8_t(v + 2);
    });
    CHECK(calls == 1 && seen == row.data() && seen_size == 3);
    CHECK(row == std::vector<uint8_t>({14, 7, 2}));  // the fake's output, not clamped after it
  }
  {  // gate on: raise never runs; 12, 5, 0 against 8, 8, 8
    std::vector<uint8_t> row = {12, 5, 0};
    int calls = 0;
    gate::ApplyRow(row, MaxOf({8, 8, 8}), true, [&](std::span<uint8_t>) { ++calls; });
    CHECK(calls == 0);
    CHECK(row == std::vector<uint8_t>({8, 5, 0}));
  }
  {  // gate on, maxima that differ per entry, and a row longer than the table: each entry by its own index
    std::vector<uint8_t> row = {12, 5, 3, 1, 9};
    gate::ApplyRow(row, MaxOf({8, 4, 2}), true, [](std::span<uint8_t> r) {
      for (uint8_t& v : r) v = 99;
    });
    CHECK(row == std::vector<uint8_t>({8, 4, 2, 0, 0}));
  }
  {  // gate off with an empty raise: the row is left as it was
    std::vector<uint8_t> row = {12, 5, 0};
    gate::ApplyRow(row, MaxOf({8, 8, 8}), false, [](std::span<uint8_t>) {});
    CHECK(row == std::vector<uint8_t>({12, 5, 0}));
  }
}

// ---- R255: the RANDOM pool ----
static void Pool() {
  const gate::RetailMax m = MaxOf({8, 3, 1});
  CHECK(gate::RandomPool(0, 12, m) == 8);
  CHECK(gate::RandomPool(0, 5, m) == 5);
  CHECK(gate::RandomPool(1, 5, m) == 3);
  CHECK(gate::RandomPool(0, 0, m) == 1);   // never 0
  CHECK(gate::RandomPool(3, 5, m) == 1);   // a character past the table: 0, raised to 1
  CHECK(gate::RandomPool(0, 256, m) == 8); // a count past a byte is read as 255 (not wrapped to 0), then clamped
  CHECK(gate::RandomPool(0, 300, m) == 8);
  CHECK(gate::RandomPool(2, 1, m) == 1);
}

// ---- rule (b) ----
static Applied Rec(uint8_t c, uint32_t model, uint32_t costume, bool replaced, int32_t before) {
  Applied a;
  a.character = c;
  a.model = model;
  a.costume = costume;
  a.label = "made up";
  a.replaced = replaced;
  a.before = before;
  return a;
}

static void Redirect() {
  // character 7: 10 records in the image; on this PC an extra replaced costume 1 (list entry 4 before) with model 10, an
  // appended costume got model 11; character 9 has a replacing record for the same model number with another `before`
  gate::LoadFacts facts;
  facts.image_records[7] = 10;
  facts.image_records[9] = 10;
  facts.applied = {Rec(9, 10, 1, true, 1), Rec(7, 10, 1, true, 4), Rec(7, 11, 5, false, -1)};
  int asked = 0;
  const auto first = [&asked] {
    ++asked;
    return uint32_t(2);
  };
  CHECK(gate::IsCustomModel(7, 10, facts) && gate::IsCustomModel(7, 11, facts) && gate::IsCustomModel(7, 12, facts));
  CHECK(!gate::IsCustomModel(7, 9, facts) && !gate::IsCustomModel(7, 0, facts) && !gate::IsCustomModel(7, 255, facts));
  CHECK(!gate::IsCustomModel(8, 200, facts));  // no image records known: nothing of hers is custom
  CHECK(!gate::IsCustomModel(99, 200, facts));
  CHECK(gate::RedirectLoad(7, 10, facts, first) == 4 && asked == 0);  // the record's retail model, her own record
  CHECK(gate::RedirectLoad(9, 10, facts, first) == 1 && asked == 0);
  CHECK(gate::RedirectLoad(7, 11, facts, first) == 2 && asked == 1);  // a record without `before`: her first retail
  CHECK(gate::RedirectLoad(7, 12, facts, first) == 2 && asked == 2);  // no record: her first retail model
  CHECK(gate::RedirectLoad(7, 9, facts, first) == 9 && asked == 2);   // retail: unchanged, nothing read
  CHECK(gate::RedirectLoad(7, 3, facts, first) == 3 && asked == 2);
  CHECK(gate::RedirectLoad(7, 255, facts, first) == 255 && asked == 2);  // "none" to the loader
  CHECK(gate::RedirectLoad(8, 200, facts, first) == 200 && asked == 2);
  {  // her list entry 0 is itself a replacing extra's model (costume 0 replaced): its `before`
    gate::LoadFacts f2;
    f2.image_records[7] = 10;
    f2.applied = {Rec(7, 10, 0, true, 6), Rec(7, 11, 5, false, -1)};
    CHECK(gate::RedirectLoad(7, 12, f2, [] { return uint32_t(10); }) == 6);
    CHECK(gate::RedirectLoad(7, 11, f2, [] { return uint32_t(10); }) == 6);
  }
  {  // two PCs, the same character and costume index 1 chosen in lockstep: PC A has the replacing extra (its lookup
     // gives model 10), PC B has none (its lookup gives the image's entry, 4) and an appended suit (model 10 there is
     // an appended costume's, never reached by index 1): both load 4
    gate::LoadFacts a;
    a.image_records[7] = 10;
    a.applied = {Rec(7, 10, 1, true, 4)};
    gate::LoadFacts b;
    b.image_records[7] = 10;
    b.applied = {Rec(7, 10, 8, false, -1)};
    const auto first_a = [] { return uint32_t(2); };
    const auto first_b = [] { return uint32_t(2); };
    CHECK(gate::RedirectLoad(7, 10, a, first_a) == 4);
    CHECK(gate::RedirectLoad(7, 4, b, first_b) == 4);
  }
  // stored and read back
  gate::ResetForTest();
  CHECK(gate::CapturedLoadFacts() == nullptr);
  gate::SetLoadFacts(facts);
  const gate::LoadFacts* got = gate::CapturedLoadFacts();
  CHECK(got != nullptr && got->image_records[7] == 10 && got->applied.size() == 3 && got->applied[1].before == 4);
  gate::SetLoadFacts(std::nullopt);
  CHECK(gate::CapturedLoadFacts() == nullptr);
}

// ---- fix round 1 (R258): the costume lookup ----
static void Lookup() {
  // character 7: 10 image records; this PC: red replaced costume 1 (entry 4 before) with model 10, an appended costume
  // got model 11; character 9 has a replacing record for model 12; character 5 a replacing record for model 10
  gate::LoadFacts facts;
  facts.image_records[7] = 10;
  facts.image_records[9] = 10;
  facts.image_records[5] = 10;
  facts.applied = {Rec(5, 10, 1, true, 3), Rec(7, 10, 1, true, 4), Rec(7, 11, 5, false, -1), Rec(9, 12, 2, true, 6)};
  CHECK(gate::RetailLookup(7, 10, true, facts) == 4);    // a replaced entry: the model it held before Apply
  CHECK(gate::RetailLookup(5, 10, true, facts) == 3);    // its own character's record, not another's
  CHECK(gate::RetailLookup(7, 11, true, facts) == 11);   // an appended costume's model: unchanged (rule (a) keeps it out)
  CHECK(gate::RetailLookup(7, 4, true, facts) == 4);     // a retail entry: unchanged
  CHECK(gate::RetailLookup(7, 0, true, facts) == 0);
  CHECK(gate::RetailLookup(7, 12, true, facts) == 12);   // custom with no record of hers: unchanged (character 9's is not)
  CHECK(gate::RetailLookup(7, 255, true, facts) == 255);
  CHECK(gate::RetailLookup(8, 10, true, facts) == 10);   // no image records known for her: nothing is custom
  CHECK(gate::RetailLookup(7, 10, false, facts) == 10);  // gate off: the lookup as today
  CHECK(gate::RetailLookup(9, 12, false, facts) == 12);
  CHECK(gate::RetailLookup(9, 12, true, facts) == 6);
  {  // a replacing record whose model is below her image count (never made by Apply): not custom, unchanged
    gate::LoadFacts odd;
    odd.image_records[7] = 10;
    odd.applied = {Rec(7, 3, 1, true, 4)};
    CHECK(gate::RetailLookup(7, 3, true, odd) == 3);
  }
  {  // the two PCs of the R253 case: A (red) WANTS 4 for costume 1, B's lookup gives 4 already
    gate::LoadFacts a;
    a.image_records[7] = 10;
    a.applied = {Rec(7, 10, 1, true, 4)};
    gate::LoadFacts b;
    b.image_records[7] = 10;
    b.applied = {Rec(7, 10, 8, false, -1)};
    CHECK(gate::RetailLookup(7, 10, true, a) == 4 && gate::RetailLookup(7, 4, true, b) == 4);
  }
}

// ---- the test seam: every value back to its initial state ----
static void Reset() {
  gate::OnRoomEntered();
  std::array<uint8_t, 3> b = {1, 2, 3};
  gate::SetRetailMax(gate::CaptureRetailMax(b));
  gate::SetLoadFacts(gate::LoadFacts{});
  gate::ResetForTest();
  CHECK(!gate::RetailOnly() && !gate::TakeOverlay() && !gate::RetailMaxCaptured() && gate::CapturedLoadFacts() == nullptr);
  gate::OnRoomEntered();
  CHECK(gate::TakeOverlay());  // a new "program run" for the test: the overlay once again
}

int main() {
  InitialValues();  // first: before any reset
  HostDraws();      // B2: its range check is the process's first HostDraw31
  RoomFlag();
  Overlay();
  Capture();
  Clamp();
  Row();
  Pool();
  Redirect();
  Lookup();
  Reset();
  gate::ResetForTest();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
