// Host test for src/doa4_library.cpp: costume identities (plan rule D5) and a character's retail head parts.
//
// Groups:
// - identity: always runs. Three pinned D5 vectors, each both ways (the literal digest, computed outside src/ with Python
//   hashlib, np_runs/cl/t6/d5_vector.py; and this suite's own SHA-1 over the D5 bytes written out here), and the fields
//   the identity must and must not depend on.
// - synthetic heads: always runs. A planted model table with two characters' blocks.
// - real image: needs DOA4_TEST_IMAGE (doa4_test_image.h). RetailHeads with a predicate that calls nothing a placeholder.
// - real archives: needs DOA4_TEST_GAME_DIR (a game folder holding chrone.afs, chrtwo.afs and chrthree.afs, opened for
//   reading only) and the image. The placeholder predicate is this test's own: the image's file table row, then the
//   archive's table of contents read by the small reader below, then the entry's bytes.
// An unset variable prints a SKIPPED line and counts nothing; a variable that is set but cannot be used FAILS.
// Built and run by run_library_test.bat.
#include "../../src/doa4_library.h"
#include "../../src/doa4_costumes.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "doa4_test_image.h"

static int g_failures = 0;
static int g_checks = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using doa4::library::Costume;
using doa4::library::File;
using doa4::library::HeadPair;
using doa4::library::Identity;
using doa4::library::kOwnHead;
using doa4::library::RetailHeads;
using Heads = std::vector<HeadPair>;

static std::string Hex(const std::array<uint8_t, 20>& digest) {
  static const char* kDigits = "0123456789abcdef";
  std::string out;
  for (uint8_t b : digest) {
    out.push_back(kDigits[b >> 4]);
    out.push_back(kDigits[b & 15]);
  }
  return out;
}

static std::string HeadsText(const Heads& heads) {
  std::string out;
  for (const HeadPair& p : heads) out += "(" + std::to_string(p.first) + "," + std::to_string(p.second) + ") ";
  return out;
}

// A list check that prints both lists when they differ.
static void CheckHeads(const char* what, const Heads& got, const Heads& want) {
  ++g_checks;
  if (got != want) {
    std::printf("FAIL %s: got [%s] want [%s]\n", what, HeadsText(got).c_str(), HeadsText(want).c_str());
    std::fflush(stdout);
    ++g_failures;
  }
}

static File F(const std::string& name, uint64_t size, char digit) { return File{name, size, std::string(40, digit)}; }

// ---------------------------------------------------------------- identity
// The D5 prefix, written out byte by byte: "doa4-costume 1" and one LF.
static std::vector<uint8_t> Prefix() {
  return {0x64, 0x6f, 0x61, 0x34, 0x2d, 0x63, 0x6f, 0x73, 0x74, 0x75, 0x6d, 0x65, 0x20, 0x31, 0x0a};
}

static void Append(std::vector<uint8_t>* bytes, uint8_t value, int count) {
  for (int i = 0; i < count; ++i) bytes->push_back(value);
}

static std::string SuiteSha1(const std::vector<uint8_t>& bytes) { return doa4_test::Sha1Hex(bytes.data(), bytes.size()); }

static void TestIdentityPins() {
  // (1) {character 5, head 0, body tpr 20 x 0x11, body cat 20 x 0x22}: 57 bytes.
  {
    Costume c;
    c.character = 5;
    c.head = 0;
    c.body_tpr = F("a.tpr", 1, '1');
    c.body_cat = F("a.cat", 2, '2');
    std::vector<uint8_t> bytes = Prefix();
    bytes.push_back(5);
    bytes.push_back(0);
    Append(&bytes, 0x11, 20);
    Append(&bytes, 0x22, 20);
    const char* pin = "2145294020ff5d0249b40c27f41ed33eb30b23f9";
    CHECK(bytes.size() == 57);
    CHECK(SuiteSha1(bytes) == pin);
    CHECK(Hex(Identity(c)) == pin);
  }
  // (2) {character 5, own head, body tpr 0x11, body cat 0x22, part tpr 0x33, part cat 0x44}: 97 bytes.
  {
    Costume c;
    c.character = 5;
    c.head = kOwnHead;
    c.body_tpr = F("b.tpr", 1, '1');
    c.body_cat = F("b.cat", 2, '2');
    c.part_tpr = F("p.tpr", 3, '3');
    c.part_cat = F("p.cat", 4, '4');
    std::vector<uint8_t> bytes = Prefix();
    bytes.push_back(5);
    bytes.push_back(255);
    Append(&bytes, 0x11, 20);
    Append(&bytes, 0x22, 20);
    Append(&bytes, 0x33, 20);
    Append(&bytes, 0x44, 20);
    const char* pin = "dbdb4281676b7f40b651493793c2b173f063c395";
    CHECK(bytes.size() == 97);
    CHECK(SuiteSha1(bytes) == pin);
    CHECK(Hex(Identity(c)) == pin);
  }
  // (3) A colour slot {character 16, head 0, body tpr 20 x 0x55, no other file}: 37 bytes.
  {
    Costume c;
    c.character = 16;
    c.head = 0;
    c.body_tpr = F("c.tpr", 1, '5');
    std::vector<uint8_t> bytes = Prefix();
    bytes.push_back(16);
    bytes.push_back(0);
    Append(&bytes, 0x55, 20);
    const char* pin = "f0403bb044cd20b6185f4899973291fdee964bf9";
    CHECK(bytes.size() == 37);
    CHECK(SuiteSha1(bytes) == pin);
    CHECK(Hex(Identity(c)) == pin);
  }
}

// Own head, four files with four different hashes.
static Costume Base() {
  Costume c;
  c.character = 5;
  c.head = kOwnHead;
  c.label = "label";
  c.source = "source";
  c.body_tpr = F("body.tpr", 100, '1');
  c.body_cat = F("body.cat", 200, '2');
  c.part_tpr = F("part.tpr", 300, '3');
  c.part_cat = F("part.cat", 400, '4');
  return c;
}

static void TestIdentityDependsOn() {
  const std::string base = Hex(Identity(Base()));
  CHECK(base == "dbdb4281676b7f40b651493793c2b173f063c395");
  // What it depends on.
  {
    Costume c = Base();
    c.character = 6;
    CHECK(Hex(Identity(c)) != base);
  }
  {
    Costume c = Base();
    c.head = 0;  // the files stay: only the head byte differs
    CHECK(Hex(Identity(c)) != base);
  }
  {
    Costume c = Base();
    c.body_tpr.sha1.back() = '0';
    CHECK(Hex(Identity(c)) != base);
  }
  {
    Costume c = Base();
    c.body_cat->sha1.back() = '0';
    CHECK(Hex(Identity(c)) != base);
  }
  {
    Costume c = Base();
    c.part_tpr->sha1.back() = '0';
    CHECK(Hex(Identity(c)) != base);
  }
  {
    Costume c = Base();
    c.part_cat->sha1.back() = '0';
    CHECK(Hex(Identity(c)) != base);
  }
  {
    Costume c = Base();
    std::swap(c.body_tpr.sha1, c.body_cat->sha1);
    CHECK(Hex(Identity(c)) != base);
  }
  {
    Costume c = Base();
    std::swap(c.part_tpr->sha1, c.part_cat->sha1);
    CHECK(Hex(Identity(c)) != base);
  }
  // What it does not depend on.
  {
    Costume c = Base();
    c.body_tpr.name = "other.tpr";
    c.body_cat->name = "other.cat";
    c.part_tpr->name = "x.tpr";
    c.part_cat->name = "x.cat";
    CHECK(Hex(Identity(c)) == base);
  }
  {
    Costume c = Base();
    c.body_tpr.size = 1;
    c.body_cat->size = 2;
    c.part_tpr->size = 3;
    c.part_cat->size = 4;
    CHECK(Hex(Identity(c)) == base);
  }
  {
    Costume c = Base();
    c.label = "another label";
    CHECK(Hex(Identity(c)) == base);
  }
  {
    Costume c = Base();
    c.source = "another source";
    CHECK(Hex(Identity(c)) == base);
  }
  {
    Costume c = Base();
    c.identity.fill(0xAB);  // a stale stored identity is not an input
    CHECK(Hex(Identity(c)) == base);
  }
  // Own head with four files against an index with two (pins 2 and 1): different.
  {
    Costume two;
    two.character = 5;
    two.head = 0;
    two.body_tpr = F("a.tpr", 1, '1');
    two.body_cat = F("a.cat", 2, '2');
    CHECK(Hex(Identity(two)) != base);
  }
}

// Outside the contract (the parser refuses these first): all zero bytes.
static void TestIdentityMalformed() {
  const std::array<uint8_t, 20> zero{};
  {
    Costume c = Base();
    c.body_cat->sha1 = "not hex";
    CHECK(Identity(c) == zero);
  }
  {
    Costume c = Base();
    c.part_cat->sha1 = std::string(40, 'A');  // upper case
    CHECK(Identity(c) == zero);
  }
}

// ---------------------------------------------------------------- synthetic heads
// Guest memory from a map; unset bytes read 0.
struct MapGuest {
  std::map<uint32_t, uint8_t> bytes;
  doa4::GuestBytes guest{[this](uint32_t a) {
                           auto it = bytes.find(a);
                           return it == bytes.end() ? uint8_t(0) : it->second;
                         },
                         [this](uint32_t a, uint8_t v) { bytes[a] = v; }};
  void Be16(uint32_t a, uint16_t v) {
    bytes[a] = uint8_t(v >> 8);
    bytes[a + 1] = uint8_t(v);
  }
  void Be32(uint32_t a, uint32_t v) {
    Be16(a, uint16_t(v >> 16));
    Be16(a + 2, uint16_t(v));
  }
  void Record(uint32_t at, uint16_t body_tpr, uint16_t body_cat, uint16_t part_tpr, uint16_t part_cat) {
    Be16(at, body_tpr);
    Be16(at + 2, body_cat);
    Be16(at + 4, part_tpr);
    Be16(at + 6, part_cat);
  }
  void Load(uint32_t start, const std::vector<uint8_t>& data) {
    for (size_t i = 0; i < data.size(); ++i) bytes[start + uint32_t(i)] = data[i];
  }
};

static void TestSyntheticHeads() {
  using doa4::costumes::kModelTable;
  MapGuest g;
  const uint32_t block0 = 0x82C50000;
  const uint32_t block1 = block0 + 8 * 7;
  g.Be32(kModelTable + 8 * 0 + 4, block0);
  g.Be32(kModelTable + 8 * 1 + 4, block1);
  // Character 0, seven records. Body tpr 100 is the test's one placeholder.
  g.Record(block0 + 8 * 0, 100, 200, 30, 31);  // placeholder body, FIRST carrier of (30,31)
  g.Record(block0 + 8 * 1, 101, 201, 20, 21);
  g.Record(block0 + 8 * 2, 102, 202, 0xFFFF, 0xFFFF);  // no head part
  g.Record(block0 + 8 * 3, 103, 203, 10, 11);
  g.Record(block0 + 8 * 4, 104, 204, 20, 21);  // repeated
  g.Record(block0 + 8 * 5, 105, 205, 30, 31);  // the later, retail carrier of (30,31)
  g.Record(block0 + 8 * 6, 106, 206, 15, 16);
  // Character 1: the last block (RecordCount 0), holding one record that a read past character 0's block would list.
  g.Record(block1, 107, 207, 40, 41);
  const auto placeholder = [](uint32_t file) { return file == 100; };
  const auto never = [](uint32_t) { return false; };
  CHECK(doa4::costumes::RecordCount(g.guest, 0) == 7);  // the fixture's precondition
  CheckHeads("synthetic, placeholder rule", RetailHeads(g.guest, 0, placeholder), Heads{{20, 21}, {10, 11}, {30, 31}, {15, 16}});
  CheckHeads("synthetic, every record", RetailHeads(g.guest, 0, never), Heads{{30, 31}, {20, 21}, {10, 11}, {15, 16}});
  CheckHeads("synthetic, empty predicate counts every record", RetailHeads(g.guest, 0, {}),
             Heads{{30, 31}, {20, 21}, {10, 11}, {15, 16}});
  CheckHeads("synthetic, the last block", RetailHeads(g.guest, 1, never), Heads{});
  CheckHeads("synthetic, character 25", RetailHeads(g.guest, 25, never), Heads{});
  // The predicate is asked about body tprs, each record's own.
  std::vector<uint32_t> asked;
  RetailHeads(g.guest, 0, [&](uint32_t file) {
    asked.push_back(file);
    return false;
  });
  CHECK((asked == std::vector<uint32_t>{100, 101, 103, 104, 105, 106}));
}

// ---------------------------------------------------------------- the image
static const Heads kKasumi{{509, 510}, {511, 512}, {513, 514}, {515, 516}};
static const Heads kLeiFang{{517, 518}, {541, 542}, {537, 538}, {519, 520}, {535, 536}, {521, 522}, {539, 540},
                            {523, 524}, {525, 526}, {527, 528}, {529, 530}, {531, 532}, {533, 534}};
static const Heads kKokoroRetail{{569, 570}, {571, 572}, {573, 574}, {575, 576}, {577, 578}, {579, 580}, {581, 582}};
static const Heads kKokoroEvery{{569, 570}, {579, 580}, {571, 572}, {573, 574}, {575, 576}, {577, 578}, {581, 582}};

static void LoadImage(MapGuest* g, const doa4_test::CostumeImage& image) {
  g->Load(doa4_test::kCostumeTablesRange.address, image.tables);
  g->Load(doa4_test::kCostumeRecordsRange.address, image.records);
  g->Load(doa4_test::kCostumeFilesRange.address, image.files);
}

static void TestImageHeads(const doa4_test::CostumeImage& image) {
  const int before = g_checks;
  MapGuest g;
  LoadImage(&g, image);
  const auto never = [](uint32_t) { return false; };
  CheckHeads("image Tina (1)", RetailHeads(g.guest, 1, never), Heads{});
  CheckHeads("image Kasumi (5)", RetailHeads(g.guest, 5, never), kKasumi);
  CheckHeads("image Lei Fang (12)", RetailHeads(g.guest, 12, never), kLeiFang);
  CheckHeads("image Kokoro (10), every record", RetailHeads(g.guest, 10, never), kKokoroEvery);
  CheckHeads("image Bayman (24)", RetailHeads(g.guest, 24, never), Heads{});
  std::printf("library real image: RUN, %d checks\n", g_checks - before);
}

// ---------------------------------------------------------------- the archives
// A CRI AFS archive's table of contents, read only: "AFS\0", a little-endian u32 entry count at offset 4, then per entry
// a little-endian {u32 offset, u32 size} from offset 8 (src/doa4_afs_overlay.cpp ReadToc, lines 110-121; the census
// np_runs/cl/t1/img_records.py entry(), lines 39-53).
struct Afs {
  std::filesystem::path path;
  std::vector<std::pair<uint32_t, uint32_t>> entries;  // (offset, size)
};

static uint32_t Le32(const uint8_t* p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }

static std::optional<Afs> ReadAfs(const std::filesystem::path& path, std::string* why) {
  std::ifstream in(path, std::ios::binary);
  uint8_t head[8] = {};
  if (!in || !in.read(reinterpret_cast<char*>(head), 8)) {
    *why = doa4_test::PathText(path) + ": cannot read";
    return std::nullopt;
  }
  if (std::memcmp(head, "AFS\0", 4) != 0) {
    *why = doa4_test::PathText(path) + ": not an AFS archive";
    return std::nullopt;
  }
  const uint32_t n = Le32(head + 4);
  if (n == 0 || n > 0x10000) {
    *why = doa4_test::PathText(path) + ": bad entry count";
    return std::nullopt;
  }
  std::vector<uint8_t> toc(8 * size_t(n));
  if (!in.read(reinterpret_cast<char*>(toc.data()), std::streamsize(toc.size()))) {
    *why = doa4_test::PathText(path) + ": the table of contents runs past the end";
    return std::nullopt;
  }
  Afs afs;
  afs.path = path;
  for (uint32_t i = 0; i < n; ++i) afs.entries.emplace_back(Le32(&toc[8 * size_t(i)]), Le32(&toc[8 * size_t(i) + 4]));
  return afs;
}

// Entry `entry` is 16 bytes of 0x77. A failed read sets *error.
static bool EmptySlot(const Afs& afs, uint32_t entry, std::string* error) {
  if (entry >= afs.entries.size()) return false;
  const auto [offset, size] = afs.entries[entry];
  if (size != 16) return false;
  std::ifstream in(afs.path, std::ios::binary);
  uint8_t bytes[16] = {};
  in.seekg(std::streamoff(offset));
  if (!in || !in.read(reinterpret_cast<char*>(bytes), 16)) {
    *error = doa4_test::PathText(afs.path) + ": entry " + std::to_string(entry) + " cannot be read";
    return false;
  }
  for (uint8_t b : bytes) {
    if (b != 0x77) return false;
  }
  return true;
}

static void TestArchiveHeads(const doa4_test::CostumeImage& image, const std::filesystem::path& dir) {
  const int before = g_checks;
  std::map<uint8_t, Afs> archives;
  std::string error;
  const std::map<uint8_t, const char*> names{{3, "chrone.afs"}, {4, "chrtwo.afs"}, {5, "chrthree.afs"}};
  for (const auto& [id, name] : names) {
    std::string why;
    std::optional<Afs> afs = ReadAfs(dir / name, &why);
    if (!afs) {
      ++g_checks;
      ++g_failures;
      std::printf("FAIL library real archives: DOA4_TEST_GAME_DIR is set but %s\n", why.c_str());
      return;
    }
    archives.emplace(id, std::move(*afs));
  }
  int placeholders = 0;
  // file -> the image's file table row {u8 archive, u8 0, be16 entry} -> the retail archive's entry.
  const auto is_placeholder = [&](uint32_t file) {
    if (file >= 1640) return false;
    const uint8_t archive = image.files[4 * size_t(file)];
    const uint32_t entry = uint32_t(image.files[4 * size_t(file) + 2]) << 8 | image.files[4 * size_t(file) + 3];
    auto it = archives.find(archive);
    if (it == archives.end()) return false;
    const bool empty = EmptySlot(it->second, entry, &error);
    if (empty) ++placeholders;
    return empty;
  };
  MapGuest g;
  LoadImage(&g, image);
  CheckHeads("archives Tina (1)", RetailHeads(g.guest, 1, is_placeholder), Heads{});
  CheckHeads("archives Kasumi (5)", RetailHeads(g.guest, 5, is_placeholder), kKasumi);
  CheckHeads("archives Lei Fang (12)", RetailHeads(g.guest, 12, is_placeholder), kLeiFang);
  const Heads kokoro = RetailHeads(g.guest, 10, is_placeholder);
  CheckHeads("archives Kokoro (10), placeholder rule", kokoro, kKokoroRetail);
  CHECK(kokoro.size() == 7 && kokoro[5] == HeadPair(579, 580));
  CHECK(placeholders > 0);  // the predicate found an empty slot (positive control)
  if (!error.empty()) {
    ++g_checks;
    ++g_failures;
    std::printf("FAIL library real archives: %s\n", error.c_str());
  }
  std::printf("library real archives: RUN, %d checks, %d placeholder answers\n", g_checks - before, placeholders);
}

// The folder named by DOA4_TEST_GAME_DIR, if set and non-empty (read as UTF-16 on Windows, as ImagePath does).
static std::optional<std::filesystem::path> GameDir() {
#ifdef _WIN32
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#endif
  const wchar_t* v = _wgetenv(L"DOA4_TEST_GAME_DIR");
#ifdef __clang__
#pragma clang diagnostic pop
#endif
#else
  const char* v = std::getenv("DOA4_TEST_GAME_DIR");
#endif
  if (!v || !*v) return std::nullopt;
  return std::filesystem::path(v);
}

int main() {
  TestIdentityPins();
  TestIdentityDependsOn();
  TestIdentityMalformed();
  TestSyntheticHeads();
  std::string why;
  const std::optional<doa4_test::CostumeImage> image = doa4_test::LoadCostumeImage(&why);
  if (image) {
    TestImageHeads(*image);
  } else if (doa4_test::ReportNoImage("library real image", why)) {
    ++g_checks;
    ++g_failures;
  }
  const std::optional<std::filesystem::path> dir = GameDir();
  if (!dir) {
    std::printf("library real archives: SKIPPED (DOA4_TEST_GAME_DIR unset)\n");
  } else if (image) {
    TestArchiveHeads(*image, *dir);
  } else {
    ++g_checks;
    ++g_failures;
    std::printf("FAIL library real archives: DOA4_TEST_GAME_DIR is set but the image is not readable (%s)\n", why.c_str());
  }
  std::printf("library: %d checks run\n", g_checks);
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
