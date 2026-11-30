// Host test for src/doa4_archive_grow.cpp: moving an archive's two ptinfo words (partition tables A and B) to new
// blocks. The guest is a map with BOTH tables planted as the image holds them (np_runs/cl/t1/img_parts.txt, census Q8:
// ptids, +4 words, +8/+12 path pointers and their strings), and an allocator that hands out blocks pre-filled with 0xEE
// (so the zeroing shows) and can fail on call N. Every write is logged, so "nothing written" is a count of writes, not a
// comparison of bytes. Each check's comment names the wrong version it excludes. Built and run by
// run_archive_grow_test.bat.

#include "../../src/doa4_archive_grow.h"

#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <utility>
#include <vector>

static int g_failures = 0;
static int g_checks = 0;  // every CHECK that ran: a mutant that skips or ends a section shows here
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace ag = doa4::archive_grow;

// The two tables as the image holds them (img_parts.txt), row by row: name, ptid, A's +4, B's +4, +8 path pointer,
// +12 path pointer (0 = none). Both tables point at the same path strings.
struct RowSpec {
  const char* name;
  uint32_t ptid, ptinfo_a, ptinfo_b, d_path, cache_path;
};
static const RowSpec kRetail[10] = {
    {"chrone.afs", 3, 0x83039fe4, 0x830b3bcc, 0x82221eb0, 0x82221e9c},
    {"chrtwo.afs", 4, 0x8303a228, 0x830b3e10, 0x82221e8c, 0x82221e78},
    {"chrthree.afs", 5, 0x8303a548, 0x830b4130, 0x82221e68, 0x82221e54},
    {"stg.afs", 1, 0x83039c30, 0x830b3818, 0x82221e48, 0},
    {"avt.afs", 0, 0x83039020, 0x830b2c08, 0x82221e3c, 0},
    {"anm.afs", 2, 0x83039e5c, 0x830b3a44, 0x82221e30, 0},
    {"cmn.afs", 6, 0x8303a958, 0x830b4540, 0x82221e24, 0x82221e14},
    {"mot.afs", 7, 0x8303aa94, 0x830b467c, 0x82221e08, 0x82221df8},
    {"snd.afs", 8, 0x8303aec8, 0x830b4ab0, 0x82221dec, 0x82221ddc},
    {"spr.afs", 9, 0x8303b30c, 0x830b4ef4, 0x82221dd0, 0x82221dc0},
};

// Fake guest memory with a write log.
struct Fake {
  std::map<uint32_t, uint8_t> mem;
  std::vector<std::pair<uint32_t, uint8_t>> writes;      // byte writes
  std::vector<std::pair<uint32_t, uint32_t>> words;      // write_be32 calls
  bool with_be32 = false;

  void Put32(uint32_t a, uint32_t v) {
    for (int k = 0; k < 4; ++k) mem[a + uint32_t(k)] = uint8_t(v >> (24 - 8 * k));
  }
  uint32_t Get32(uint32_t a) const {
    uint32_t v = 0;
    for (int k = 0; k < 4; ++k) {
      const auto it = mem.find(a + uint32_t(k));
      v = (v << 8) | (it == mem.end() ? 0u : it->second);
    }
    return v;
  }
  void PutString(uint32_t a, const std::string& s) {
    for (size_t i = 0; i < s.size(); ++i) mem[a + uint32_t(i)] = uint8_t(s[i]);
    mem[a + uint32_t(s.size())] = 0;
  }
  doa4::GuestBytes Guest() {
    doa4::GuestBytes g;
    g.read = [this](uint32_t a) {
      const auto it = mem.find(a);
      return it == mem.end() ? uint8_t(0) : it->second;
    };
    g.write = [this](uint32_t a, uint8_t v) {
      writes.push_back({a, v});
      mem[a] = v;
    };
    if (with_be32) {
      g.write_be32 = [this](uint32_t a, uint32_t v) {
        words.push_back({a, v});
        Put32(a, v);
      };
    }
    return g;
  }
};

// Plants table A in row order `order_a` and table B in row order `order_b` (row i of the table = kRetail[order[i]]).
static void Plant(Fake& f, const int order_a[10], const int order_b[10]) {
  for (int i = 0; i < 10; ++i) {
    for (int t = 0; t < 2; ++t) {
      const RowSpec& r = kRetail[t == 0 ? order_a[i] : order_b[i]];
      const uint32_t at = (t == 0 ? ag::kTableA : ag::kTableB) + 28 * uint32_t(i);
      f.Put32(at, r.ptid);
      f.Put32(at + 4, t == 0 ? r.ptinfo_a : r.ptinfo_b);
      f.Put32(at + 8, r.d_path);
      f.Put32(at + 12, r.cache_path);
      f.Put32(at + 16, 0x11111111u * uint32_t(i + 1));  // boot-written words, nonzero so a stray write shows
      f.Put32(at + 20, 0x22222222u);
      f.Put32(at + 24, 0x33333333u);
    }
  }
  for (const RowSpec& r : kRetail) {
    f.PutString(r.d_path, std::string("d:\\") + r.name);
    if (r.cache_path) f.PutString(r.cache_path, std::string("cache:\\") + r.name);
  }
}

static const int kSame[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

// Every word of both tables, for "the other rows are unchanged".
static std::vector<uint32_t> Tables(const Fake& f) {
  std::vector<uint32_t> w;
  for (uint32_t base : {ag::kTableA, ag::kTableB}) {
    for (uint32_t k = 0; k < 70; ++k) w.push_back(f.Get32(base + 4 * k));
  }
  return w;
}

// An allocator: blocks at 0x40000000 + 0x100000 * call, each pre-filled with 0xEE over size + 16 bytes; call
// `fail_on` (1-based) returns 0.
struct Alloc {
  Fake* f = nullptr;
  int fail_on = 0;
  std::vector<uint32_t> sizes;
  doa4::costumes::AllocFn Fn() {
    return [this](uint32_t size) -> uint32_t {
      sizes.push_back(size);
      if (int(sizes.size()) == fail_on) return 0;
      const uint32_t at = 0x40000000u + 0x100000u * uint32_t(sizes.size());
      for (uint32_t k = 0; k < size + 16; ++k) f->mem[at + k] = 0xEE;
      return at;
    };
  }
};

static bool Zeroed(const Fake& f, uint32_t at, uint32_t n) {
  for (uint32_t k = 0; k < n; ++k) {
    const auto it = f.mem.find(at + k);
    if (it == f.mem.end() || it->second != 0) return false;
  }
  return true;
}

static bool Contains(const std::string& s, const char* part) { return s.find(part) != std::string::npos; }

// The constants, from the census (img_parts.txt: lis -32056 + addi -2072 and lis -32058 + addi -4856; 10 rows x 28).
static void TestConstants() {
  std::printf("-- TestConstants\n");
  CHECK(ag::kTableA == 0x82C7F7E8u);
  CHECK(ag::kTableB == 0x82C5ED08u);
  CHECK(ag::kRowBytes == 28u && ag::kRows == 10u);
  CHECK(ag::BlockBytes(73) == 580u);  // chrone's retail B block (census Q8: 580 bytes = 288 + 4 * 73)
  CHECK(ag::BlockBytes(0) == 288u && ag::BlockBytes(65536) == 262432u);
}

// The named archive's two words move; nothing else in either table changes; both blocks are zeroed, and only them.
static void TestGrowChrone() {
  std::printf("-- TestGrowChrone\n");
  Fake f;
  Plant(f, kSame, kSame);
  const std::vector<uint32_t> before = Tables(f);
  Alloc al{&f};
  ag::Grown g;
  const std::string why = ag::Grow(f.Guest(), al.Fn(), "chrone.afs", 1000, &g);
  CHECK(why.empty());
  if (!why.empty()) std::printf("  why: %s\n", why.c_str());
  // Two allocations of 288 + 4 * 1000 = 4288 bytes (excludes one block shared by both tables, and mode 0's 284 + 2N).
  CHECK(al.sizes == (std::vector<uint32_t>{4288, 4288}));
  CHECK(g.bytes == 4288);
  CHECK(g.row_a == 0 && g.old_a == 0x83039fe4u && g.row_b == 0 && g.old_b == 0x830b3bccu);
  CHECK(g.new_a == 0x40100000u && g.new_b == 0x40200000u);  // the first block to A, the second to B
  CHECK(f.Get32(ag::kTableA + 4) == g.new_a);
  CHECK(f.Get32(ag::kTableB + 4) == g.new_b);
  // Every other word of both tables unchanged (excludes writing the row's other words or another row's).
  std::vector<uint32_t> after = Tables(f), want = before;
  want[1] = g.new_a;
  want[70 + 1] = g.new_b;
  CHECK(after == want);
  // Both blocks zeroed over exactly 4288 bytes: the byte after each is still 0xEE (excludes zeroing too far).
  CHECK(Zeroed(f, g.new_a, 4288) && Zeroed(f, g.new_b, 4288));
  CHECK(f.mem[g.new_a + 4288] == 0xEE && f.mem[g.new_b + 4288] == 0xEE);
  // Every write lands in a block or in one of the two words.
  bool inside = true;
  for (const auto& [a, v] : f.writes) {
    const bool word = (a >= ag::kTableA + 4 && a < ag::kTableA + 8) || (a >= ag::kTableB + 4 && a < ag::kTableB + 8);
    const bool block = (a >= g.new_a && a < g.new_a + 4288) || (a >= g.new_b && a < g.new_b + 4288);
    inside = inside && (word || block);
  }
  CHECK(inside);
  CHECK(f.writes.size() == 2 * 4288 + 8);
}

// Another row: chrtwo is row 1 in both tables (excludes "always row 0").
static void TestGrowChrtwo() {
  std::printf("-- TestGrowChrtwo\n");
  Fake f;
  Plant(f, kSame, kSame);
  Alloc al{&f};
  ag::Grown g;
  CHECK(ag::Grow(f.Guest(), al.Fn(), "chrtwo.afs", 80, &g).empty());
  CHECK(g.row_a == 1 && g.row_b == 1 && g.old_a == 0x8303a228u && g.old_b == 0x830b3e10u && g.bytes == 608);
  CHECK(f.Get32(ag::kTableA + 28 + 4) == g.new_a && f.Get32(ag::kTableB + 28 + 4) == g.new_b);
  CHECK(f.Get32(ag::kTableA + 4) == 0x83039fe4u && f.Get32(ag::kTableB + 4) == 0x830b3bccu);  // chrone untouched
}

// Each table is searched on its own: chrone is row 0 in A and row 3 in B (B rotated), and B's path is upper case.
// Excludes using A's row index in B, and a case-sensitive compare.
static void TestRowsFoundPerTable() {
  std::printf("-- TestRowsFoundPerTable\n");
  Fake f;
  const int rotated[10] = {7, 8, 9, 0, 1, 2, 3, 4, 5, 6};
  Plant(f, kSame, rotated);
  const uint32_t upper = 0x82221000;
  f.PutString(upper, "D:\\CHRONE.AFS");
  f.Put32(ag::kTableB + 28 * 3 + 8, upper);
  Alloc al{&f};
  ag::Grown g;
  const std::string why = ag::Grow(f.Guest(), al.Fn(), "chrone.afs", 146, &g);
  CHECK(why.empty());
  CHECK(g.row_a == 0 && g.row_b == 3 && g.old_b == 0x830b3bccu);
  CHECK(f.Get32(ag::kTableB + 28 * 3 + 4) == g.new_b);
  CHECK(f.Get32(ag::kTableB + 4) == kRetail[7].ptinfo_b);  // B's row 0 (mot) untouched
}

// The name is the path's last component, whole: a decoy 'd:\xchrone.afs' in A's row 0 (with anm's ptid) and chrone's
// row moved to A's row 5. Excludes an "ends with" match (it takes row 0 first).
static void TestWholeNameMatch() {
  std::printf("-- TestWholeNameMatch\n");
  Fake f;
  const int order_a[10] = {5, 1, 2, 3, 4, 0, 6, 7, 8, 9};  // anm in row 0, chrone in row 5
  Plant(f, order_a, kSame);
  const uint32_t decoy = 0x82221000;
  f.PutString(decoy, "d:\\xchrone.afs");
  f.Put32(ag::kTableA + 8, decoy);
  Alloc al{&f};
  ag::Grown g;
  const std::string why = ag::Grow(f.Guest(), al.Fn(), "chrone.afs", 146, &g);
  CHECK(why.empty());
  if (!why.empty()) std::printf("  why: %s\n", why.c_str());
  CHECK(g.row_a == 5 && g.old_a == 0x83039fe4u && g.row_b == 0);
}

// The refusals: each by its own text, with no write at all and no allocation (or the allocations stated).
static void ExpectRefused(Fake& f, Alloc& al, const char* archive, uint32_t count, const char* part,
                          size_t allocs) {
  const std::vector<uint32_t> before = Tables(f);
  ag::Grown g;
  g.row_a = 77;
  const std::string why = ag::Grow(f.Guest(), al.Fn(), archive, count, &g);
  const bool ok = Contains(why, part);
  if (!ok) std::printf("  want a reason with '%s', got '%s'\n", part, why.c_str());
  CHECK(ok);
  CHECK(f.writes.empty() && f.words.empty());
  CHECK(Tables(f) == before);
  CHECK(al.sizes.size() == allocs);
  CHECK(g.row_a == 77);  // *out left alone
}

static void TestRefusals() {
  std::printf("-- TestRefusals\n");
  {  // unknown archive
    Fake f;
    Plant(f, kSame, kSame);
    Alloc al{&f};
    ExpectRefused(f, al, "nothing.afs", 100, "no row of table A names nothing.afs", 0);
  }
  {  // present in A only: B's row 0 names another file
    Fake f;
    Plant(f, kSame, kSame);
    const uint32_t other = 0x82221000;
    f.PutString(other, "d:\\other.afs");
    f.Put32(ag::kTableB + 8, other);
    Alloc al{&f};
    ExpectRefused(f, al, "chrone.afs", 100, "no row of table B names chrone.afs", 0);
  }
  {  // present in B only: A's row 0 has no path
    Fake f;
    Plant(f, kSame, kSame);
    f.Put32(ag::kTableA + 8, 0);
    Alloc al{&f};
    ExpectRefused(f, al, "chrone.afs", 100, "no row of table A names chrone.afs", 0);
  }
  {  // two rows of A name it
    Fake f;
    Plant(f, kSame, kSame);
    f.Put32(ag::kTableA + 28 * 5 + 8, kRetail[0].d_path);
    Alloc al{&f};
    ExpectRefused(f, al, "chrone.afs", 100, "2 rows of table A name chrone.afs", 0);
  }
  {  // the two rows disagree on ptid
    Fake f;
    Plant(f, kSame, kSame);
    f.Put32(ag::kTableB, 4);
    Alloc al{&f};
    ExpectRefused(f, al, "chrone.afs", 100, "ptid 3 in table A, 4 in table B", 0);
  }
  {  // a row whose ptinfo word is 0 (no block to move from: not a row the game built)
    Fake f;
    Plant(f, kSame, kSame);
    f.Put32(ag::kTableB + 4, 0);
    Alloc al{&f};
    ExpectRefused(f, al, "chrone.afs", 100, "chrone.afs: ptid 3, ptinfo words 0x83039fe4 and 0x00000000", 0);
  }
  {  // a ptid past the 256-word pointer table (census Q8: ptid <= 255)
    Fake f;
    Plant(f, kSame, kSame);
    f.Put32(ag::kTableA, 256);
    f.Put32(ag::kTableB, 256);
    Alloc al{&f};
    ExpectRefused(f, al, "chrone.afs", 100, "chrone.afs: ptid 256, ptinfo words", 0);
  }
  {  // the first allocation fails
    Fake f;
    Plant(f, kSame, kSame);
    Alloc al{&f, 1};
    ExpectRefused(f, al, "chrone.afs", 100, "no guest block of 688 bytes for table A", 1);
  }
  {  // the second allocation fails: the first block stays allocated, unused, and is not written either
    Fake f;
    Plant(f, kSame, kSame);
    Alloc al{&f, 2};
    ExpectRefused(f, al, "chrone.afs", 100, "no guest block of 688 bytes for table B", 2);
    CHECK(f.mem[0x40100000u] == 0xEE);  // not zeroed: nothing is written before both allocations succeed
  }
  {  // count limits on both sides: 0 and 65537 refused, 65536 accepted
    Fake f;
    Plant(f, kSame, kSame);
    Alloc al{&f};
    ExpectRefused(f, al, "chrone.afs", 0, "count 0 is not 1 to 65536", 0);
    ExpectRefused(f, al, "chrone.afs", 65537, "count 65537 is not 1 to 65536", 0);
    ag::Grown g;
    CHECK(ag::Grow(f.Guest(), al.Fn(), "chrone.afs", 65536, &g).empty() && g.bytes == 262432);
  }
}

// With write_be32 given, each word is one store (the game may read the row meanwhile): no byte write to either word.
static void TestWordStores() {
  std::printf("-- TestWordStores\n");
  Fake f;
  f.with_be32 = true;
  Plant(f, kSame, kSame);
  Alloc al{&f};
  ag::Grown g;
  CHECK(ag::Grow(f.Guest(), al.Fn(), "chrone.afs", 73, &g).empty());
  CHECK(f.words.size() == 2);
  if (f.words.size() == 2) {
    CHECK(f.words[0].first == ag::kTableA + 4 && f.words[0].second == g.new_a);
    CHECK(f.words[1].first == ag::kTableB + 4 && f.words[1].second == g.new_b);
  }
  bool no_byte_to_words = true;
  for (const auto& [a, v] : f.writes) {
    if ((a >= ag::kTableA && a < ag::kTableA + 280) || (a >= ag::kTableB && a < ag::kTableB + 280)) {
      no_byte_to_words = false;
    }
  }
  CHECK(no_byte_to_words);
  CHECK(g.bytes == 580);
}

int main() {
  TestConstants();
  TestGrowChrone();
  TestGrowChrtwo();
  TestRowsFoundPerTable();
  TestWholeNameMatch();
  TestRefusals();
  TestWordStores();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
