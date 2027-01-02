// Host test of the DOA2U stages' number tables (src/doa4_doa2u_stage_tables.h) on made-up motion files: every number
// lands in its field, and a stage whose file is missing, damaged or makes no sense is refused with a reason, once for
// each table and each rule, at the last good and the first bad value. The real tables are compared with the old code by
// a program outside the repository. Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#include "../../src/doa4_doa2u_stage_tables.h"
#include "../../src/doa4_utf8.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <limits>
#include <map>
#include <string>
#include <system_error>
#include <tuple>
#include <vector>

#if defined(_WIN32)
#define NOMINMAX
#include <windows.h>
#endif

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

namespace fs = std::filesystem;
using namespace doa4::doa2u_stages;

namespace {

constexpr uint32_t kPeaks = 1, kZack = 2, kSea = 3;

// ---- a motion file in the making ----

struct Table {
  std::array<uint32_t, 3> dims{};
  std::vector<float> floats;
  std::vector<int16_t> shorts;
  bool is_short = false;
  uint32_t Columns() const { return dims[1] ? dims[1] : 1; }
  float& F(uint32_t row, uint32_t column) { return floats[size_t(row) * Columns() + column]; }
};
using File = std::map<std::string, Table>;

size_t Count(const std::array<uint32_t, 3>& d) { return size_t(d[0]) * (d[1] ? d[1] : 1) * (d[2] ? d[2] : 1); }

// Every table counts up from its own number, so no two places of a file hold the same value in one stage's float tables.
void AddFloats(File& f, const char* name, uint32_t rows, uint32_t columns) {
  Table t;
  t.dims = {rows, columns, 0};
  const float from = float(f.size() + 1) * 1000.0f;
  for (size_t i = 0; i < Count(t.dims); ++i) t.floats.push_back(from + float(i) * 0.25f);
  f[name] = t;
}
void AddShorts(File& f, const char* name, uint32_t rows, uint32_t columns = 0, uint32_t layers = 0) {
  Table t;
  t.dims = {rows, columns, layers};
  t.is_short = true;
  const int from = int(f.size()) * 7 - 30000;
  for (size_t i = 0; i < Count(t.dims); ++i) t.shorts.push_back(int16_t(from + int(i % 60000)));
  f[name] = t;
}

File Peaks() {
  File f;
  AddFloats(f, "BunnyClips", kRabbitClips, 3);
  for (uint32_t i = 0; i < kRabbitClips; ++i) {
    f["BunnyClips"].F(i, 0) = float(i * 50);
    f["BunnyClips"].F(i, 1) = float(i + 2);
  }
  AddShorts(f, "BunnyKeys", 373, 53);
  AddFloats(f, "Gl1CliffRimPts", 9, 2);
  AddFloats(f, "Gl2Crystals", 5, 2);
  AddFloats(f, "Gl1SlopeEdge", 3, 2);
  AddFloats(f, "GlSuns", 2, 3);
  AddFloats(f, "Gl2Skylight", 1, 2);
  AddFloats(f, "RabbitJoints", kRabbitBones, 3);
  AddFloats(f, "Gl2SparkDrag", 1, 1);
  f["Gl2SparkDrag"].F(0, 0) = 0.5f;
  AddShorts(f, "Gl2SparkColors", 8, 3);
  for (int i = 0; i < 24; ++i) f["Gl2SparkColors"].shorts[size_t(i)] = int16_t(i * 11);
  AddShorts(f, "RabbitParents", kRabbitBones);
  for (uint32_t i = 0; i < kRabbitBones; ++i) f["RabbitParents"].shorts[i] = int16_t(i / 2);
  return f;
}

File Zack() {
  File f;
  AddFloats(f, "BcHeroCrowns", 6, 3);
  AddFloats(f, "BcHeroTrunks", 6, 3);
  AddFloats(f, "BcSun", 1, 3);
  return f;
}

File Sea() {
  File f;
  AddFloats(f, "FishSchools", kFishSchools, 12);
  AddShorts(f, "FishSpeciesCounts", kFishSpecies);
  for (int16_t& n : f["FishSpeciesCounts"].shorts) n = 72;
  for (uint32_t i = 0; i < kFishSchools; ++i) {
    Table& t = f["FishSchools"];
    t.F(i, 0) = float(i % kFishSpecies);
    t.F(i, 1) = float(1 + i % 24);
    t.F(i, 2) = float(3 * i);
    t.F(i, 3) = float(4 + i % 5);
    t.F(i, 4) = float(24 * (i / kFishSpecies));
    t.F(i, 5) = float(i % 4) + 0.5f;
  }
  AddFloats(f, "FishSchoolPts", 149, 3);
  AddFloats(f, "BigSwimmers", kBigSwimmers, 9);
  for (uint32_t i = 0; i < kBigSwimmers; ++i) {
    Table& t = f["BigSwimmers"];
    t.F(i, 0) = float(i * 16);
    t.F(i, 1) = float(10 + i);
    t.F(i, 3) = float(int(i) * 100 - 150);
    t.F(i, 7) = float(i & 1u);
    t.F(i, 8) = float(i / 2u);
  }
  AddFloats(f, "BigSwimmerPts", 64, 3);
  AddFloats(f, "SpecialWaypoints", 11, 3);
  AddFloats(f, "JellyPos", 10, 3);
  AddFloats(f, "ChainAnchors", 4, 2);
  AddFloats(f, "SeaFishMotion", 2, 13);
  AddFloats(f, "SeaGodrayDrift", 8, 0);
  AddFloats(f, "SeaFishWag", 1, 2);
  AddFloats(f, "SeaTunnel", 1, 4);
  AddFloats(f, "ChainMotion", 1, 4);
  AddFloats(f, "SpecialMotion", 1, 7);
  for (uint32_t i = 0; i < 3; ++i) f["SpecialMotion"].F(0, i) = 0.25f * float(i + 1);
  AddShorts(f, "MorphShark0Body", 5, 186, 3);
  AddShorts(f, "MorphShark1Body", 5, 186, 3);
  AddShorts(f, "MorphShark2Body", 5, 186, 3);
  AddShorts(f, "MorphWhaleBody", 5, 355, 3);
  AddShorts(f, "MorphShark0Caust", 5, 51, 3);
  AddShorts(f, "MorphShark1Caust", 5, 51, 3);
  AddShorts(f, "MorphShark2Caust", 5, 51, 3);
  AddShorts(f, "MorphWhaleCaust", 5, 79, 3);
  AddShorts(f, "MorphSpecialBody", 11, 424, 3);
  return f;
}

File Of(uint32_t kind) { return kind == kPeaks ? Peaks() : kind == kZack ? Zack() : Sea(); }

void PutU32(std::string& out, size_t v) {
  for (int i = 0; i < 4; ++i) out.push_back(char(uint32_t(v) >> (8 * i)));
}

std::string Bytes(const File& f) {
  std::string head = "D2MO", body;
  PutU32(head, 1);
  PutU32(head, f.size());
  const size_t at = 12 + 45 * f.size();
  for (const auto& [name, t] : f) {
    while ((at + body.size()) % 16) body.push_back(0);
    std::string field = name;
    field.resize(24);
    head += field;
    head.push_back(t.is_short ? 2 : 1);
    for (uint32_t d : t.dims) PutU32(head, d);
    PutU32(head, at + body.size());
    const size_t length = t.is_short ? t.shorts.size() * 2 : t.floats.size() * 4;
    PutU32(head, length);
    const char* data = t.is_short ? reinterpret_cast<const char*>(t.shorts.data()) : reinterpret_cast<const char*>(t.floats.data());
    body.append(data, length);
  }
  return head + body;
}

// ---- running it ----

fs::path Dir() { return fs::temp_directory_path() / "doa4_doa2u_stage_tables_test" / "stage"; }

void Put(const std::string& bytes) {
  fs::create_directories(Dir());
  std::ofstream(Dir() / "motion.bin", std::ios::binary | std::ios::trunc).write(bytes.data(), std::streamsize(bytes.size()));
}

// The reason, or "listed". Asserts that a refused stage changes nothing.
std::string Verdict(uint32_t kind, const File& f) {
  Put(Bytes(f));
  StageTables tables;
  std::string why;
  if (tables.Load(Dir() / "motion.bin", kind, &why)) {
    CHECK(why.empty() && tables.Has(kind));
    return "listed";
  }
  CHECK(!tables.frozen_peaks && !tables.zack_island && !tables.aquarium && !tables.Has(kind));
  return why;
}

using Change = std::function<void(File&)>;
std::string With(uint32_t kind, const Change& change) {
  File f = Of(kind);
  change(f);
  return Verdict(kind, f);
}

// One number of a float table set to `v`.
std::string Set(uint32_t kind, const char* table, uint32_t row, uint32_t column, float v) {
  return With(kind, [&](File& f) { f[table].F(row, column) = v; });
}

// ---- the tests ----

bool Same(const Point& p, Table& t, uint32_t row) { return p[0] == t.F(row, 0) && p[1] == t.F(row, 1) && p[2] == t.F(row, 2); }

template <size_t N>
bool Same(const std::array<Point, N>& got, Table& t) {
  for (uint32_t i = 0; i < N; ++i) {
    if (!Same(got[i], t, i)) return false;
  }
  return t.dims[0] == N;
}

bool Same(const Shape& got, const Table& t) {
  if (got.points != t.dims[1] || got.all.size() * 3 != t.shorts.size()) return false;
  for (uint32_t pose = 0; pose < t.dims[0]; ++pose) {
    for (uint32_t i = 0; i < got.points; ++i) {
      for (uint32_t c = 0; c < 3; ++c) {
        if (got.Pose(pose)[i][c] != t.shorts[(size_t(pose) * got.points + i) * 3 + c]) return false;
      }
    }
  }
  return true;
}

void TestEveryNumberLandsInItsField() {
  StageTables all;
  std::string why;
  CHECK(!all.Has(kPeaks) && !all.Has(kZack) && !all.Has(kSea));
  File f = Peaks();
  Put(Bytes(f));
  CHECK(all.Load(Dir() / "motion.bin", kPeaks, &why));
  CHECK(all.Has(kPeaks) && !all.Has(kZack) && !all.Has(kSea));
  if (const auto* t = all.frozen_peaks.get()) {
    for (uint32_t i = 0; i < kRabbitClips; ++i) {
      const RabbitClip& c = t->rabbit_clips[i];
      CHECK(c.offset == i * 50 && c.count == i + 2 && c.fps == f["BunnyClips"].F(i, 2));
    }
    CHECK(sizeof(RabbitKey) == 53 * sizeof(int16_t));
    bool same = true;
    for (uint32_t i = 0; i < 373; ++i) {
      const int16_t* want = &f["BunnyKeys"].shorts[size_t(i) * 53];
      const RabbitKey& k = t->rabbit_keys[i];
      same = same && k.root_y_10k == want[0] && k.fwd_step_10k == want[1];
      for (uint32_t b = 0; b < 17; ++b) {
        for (uint32_t c = 0; c < 3; ++c) same = same && k.rot_mrad[b][c] == want[2 + b * 3 + c];
      }
    }
    CHECK(same);
    for (uint32_t i = 0; i < 9; ++i) CHECK(t->cliff_rim[i].x == f["Gl1CliffRimPts"].F(i, 0) && t->cliff_rim[i].z == f["Gl1CliffRimPts"].F(i, 1));
    for (uint32_t i = 0; i < 5; ++i) CHECK(t->crystals[i].x == f["Gl2Crystals"].F(i, 0) && t->crystals[i].z == f["Gl2Crystals"].F(i, 1));
    for (uint32_t i = 0; i < 3; ++i) {
      CHECK(t->slope_edge[i].x == f["Gl1SlopeEdge"].F(i, 0) && t->slope_edge[i].z == f["Gl1SlopeEdge"].F(i, 1));
    }
    CHECK(Same(t->suns, f["GlSuns"]));
    CHECK(t->skylight.x == f["Gl2Skylight"].F(0, 0) && t->skylight.z == f["Gl2Skylight"].F(0, 1));
    CHECK(Same(t->rabbit_joints, f["RabbitJoints"]));
    CHECK(t->spark_drag == 0.5f);
    for (uint32_t i = 0; i < 8; ++i) CHECK(t->spark_colors[i] == ((33 * i) << 16 | (33 * i + 11) << 8 | (33 * i + 22)));
    for (uint32_t i = 0; i < kRabbitBones; ++i) CHECK(t->rabbit_parents[i] == i / 2);
  }
  f = Zack();
  Put(Bytes(f));
  CHECK(all.Load(Dir() / "motion.bin", kZack, &why));
  if (const auto* t = all.zack_island.get()) {
    CHECK(Same(t->palm_trunks, f["BcHeroTrunks"]));
    CHECK(Same(t->palm_crowns, f["BcHeroCrowns"]));
    CHECK(Same(t->sun, f["BcSun"], 0));
  }
  f = Sea();
  Put(Bytes(f));
  CHECK(all.Load(Dir() / "motion.bin", kSea, &why));
  CHECK(all.Has(kPeaks) && all.Has(kZack) && all.Has(kSea) && why.empty());
  if (const auto* t = all.aquarium.get()) {
    for (uint32_t i = 0; i < kFishSpecies; ++i) CHECK(t->species_counts[i] == f["FishSpeciesCounts"].shorts[i]);
    for (uint32_t i = 0; i < kFishSchools; ++i) {
      const FishSchool& s = t->schools[i];
      Table& w = f["FishSchools"];
      CHECK(s.species_idx == w.F(i, 0) && s.count == w.F(i, 1) && s.pt_start == w.F(i, 2) && s.pt_count == w.F(i, 3) &&
            s.copy_offset == w.F(i, 4) && s.init_u == w.F(i, 5) && s.speed == w.F(i, 6) && s.du_step == w.F(i, 7) &&
            s.spread_xz == w.F(i, 8) && s.spread_y == w.F(i, 9) && s.scale_min == w.F(i, 10) && s.scale_max == w.F(i, 11));
    }
    for (uint32_t i = 0; i < kBigSwimmers; ++i) {
      const BigSwimmer& s = t->big_swimmers[i];
      Table& w = f["BigSwimmers"];
      CHECK(s.pt_start == w.F(i, 0) && s.pt_count == w.F(i, 1) && s.speed == w.F(i, 2) && float(s.freq) == w.F(i, 3) &&
            s.amp == w.F(i, 4) && s.scale == w.F(i, 5) && s.fade_r == w.F(i, 6) && s.axis == w.F(i, 7) &&
            s.can_roll == w.F(i, 8));
    }
    CHECK(Same(t->school_paths, f["FishSchoolPts"]));
    CHECK(Same(t->big_paths, f["BigSwimmerPts"]));
    CHECK(Same(t->special_waypoints, f["SpecialWaypoints"]));
    CHECK(Same(t->jellyfish, f["JellyPos"]));
    for (uint32_t i = 0; i < 4; ++i) {
      CHECK(t->chain_anchors[i][0] == f["ChainAnchors"].F(i, 0) && t->chain_anchors[i][1] == f["ChainAnchors"].F(i, 1));
    }
    for (uint32_t i = 0; i < 2; ++i) {
      const doa4::sea_fish::MotionParams& m = i ? t->motion_under_glass : t->motion_open_water;
      Table& w = f["SeaFishMotion"];
      CHECK(m.point_speed == w.F(i, 0) && m.lead_fast == w.F(i, 1) && m.lead_slow == w.F(i, 2) && m.lead_accel == w.F(i, 3) &&
            m.lead_far == w.F(i, 4) && m.lead_near == w.F(i, 5) && m.fast == w.F(i, 6) && m.slow == w.F(i, 7) &&
            m.accel == w.F(i, 8) && m.far_gap == w.F(i, 9) && m.near_gap == w.F(i, 10) && m.spacing == w.F(i, 11) &&
            m.offset == w.F(i, 12));
    }
    for (uint32_t i = 0; i < 8; ++i) CHECK(t->godray_drift[i] == f["SeaGodrayDrift"].F(i, 0));
    Table &wag = f["SeaFishWag"], &tunnel = f["SeaTunnel"], &chain = f["ChainMotion"], &m = f["SpecialMotion"];
    CHECK(t->fish_wag.turn == wag.F(0, 0) && t->fish_wag.beat == wag.F(0, 1));
    CHECK(t->tunnel.rings_y == tunnel.F(0, 0) && t->tunnel.rings_z == tunnel.F(0, 1) && t->tunnel.end_z == tunnel.F(0, 2) &&
          t->tunnel.left_x == tunnel.F(0, 3));
    CHECK(t->chain_motion.keeps == chain.F(0, 0) && t->chain_motion.back == chain.F(0, 1) &&
          t->chain_motion.follows == chain.F(0, 2) && t->chain_motion.knock == chain.F(0, 3));
    CHECK(t->special_motion.drag == m.F(0, 0) && t->special_motion.brake == m.F(0, 1) && t->special_motion.idle_brake == m.F(0, 2) &&
          t->special_motion.thrust == m.F(0, 3) && t->special_motion.drift == m.F(0, 4) &&
          t->special_motion.slow == m.F(0, 5) && t->special_motion.fastest == m.F(0, 6));
    const char* const animals[] = {"Shark0", "Shark1", "Shark2", "Whale"};
    for (uint32_t i = 0; i < kBigSwimmers; ++i) {
      CHECK(Same(t->big_bodies[i], f[std::string("Morph") + animals[i] + "Body"]));
      CHECK(Same(t->big_caustics[i], f[std::string("Morph") + animals[i] + "Caust"]));
    }
    CHECK(Same(t->special_body, f["MorphSpecialBody"]));
  }
}

void TestNoGoodFile() {
  StageTables tables;
  std::string why;
  fs::remove_all(Dir());
  CHECK(!tables.Load(Dir() / "motion.bin", kPeaks, &why) && why == "there is no motion.bin in its folder");
  fs::create_directories(Dir() / "motion.bin");  // a folder of that name
  CHECK(!tables.Load(Dir() / "motion.bin", kPeaks, &why) && why == "there is no motion.bin in its folder");
  fs::remove_all(Dir());
  Put("");
  CHECK(!tables.Load(Dir() / "motion.bin", kPeaks, &why) && why == "motion.bin: the file ends inside its header");
  Put(Bytes(Peaks()).substr(0, 5000));
  CHECK(!tables.Load(Dir() / "motion.bin", kPeaks, &why) && why == "motion.bin: table BunnyKeys runs past the end of the file");
  Put(Bytes(Peaks()) + std::string(1u << 20, 'x'));
  CHECK(!tables.Load(Dir() / "motion.bin", kPeaks, &why) && why == "motion.bin is too large");
  CHECK(!tables.Has(kPeaks));
  Put(Bytes(Peaks()));
  for (uint32_t kind : {0u, 4u, 0x01000000u, 257u}) {
    CHECK(!tables.Load(Dir() / "motion.bin", kind, &why) && why == "its stage data is of no kind this version knows");
    CHECK(!tables.Has(kind));
  }
  CHECK(tables.Load(Dir() / "motion.bin", kPeaks, nullptr));
}

// A stage gets no other stage's file, and a stage that was taken in is not lost by a bad one after it.
void TestSecondFile() {
  CHECK(Verdict(kPeaks, Zack()) == "motion.bin: table BunnyClips is missing");
  CHECK(Verdict(kZack, Sea()) == "motion.bin: table BcHeroCrowns is missing");
  StageTables tables;
  std::string why;
  Put(Bytes(Zack()));
  CHECK(tables.Load(Dir() / "motion.bin", kZack, &why));
  const ZackIslandTables* first = tables.zack_island.get();
  File f = Zack();
  f["BcHeroTrunks"].F(0, 0) = 5.0f;
  Put(Bytes(f));
  CHECK(tables.Load(Dir() / "motion.bin", kZack, &why));
  CHECK(tables.zack_island.get() == first);
  f.erase("BcHeroTrunks");
  Put(Bytes(f));
  CHECK(!tables.Load(Dir() / "motion.bin", kZack, &why) && why == "motion.bin: table BcHeroTrunks is missing");
  CHECK(tables.zack_island.get() == first && tables.Has(kZack));
}

void TestEveryTableAndSize() {
  int tables = 0;
  for (uint32_t kind : {kPeaks, kZack, kSea}) {
    CHECK(Verdict(kind, Of(kind)) == "listed");
    for (const auto& [name, good] : Of(kind)) {
      ++tables;
      const std::string at = "motion.bin: table " + name;
      CHECK(With(kind, [&](File& f) { f.erase(name); }) == at + " is missing");
      CHECK(With(kind, [&](File& f) {  // the other type
              Table& t = f[name];
              t.is_short = !t.is_short;
              t.floats.assign(Count(t.dims), 1.0f);
              t.shorts.assign(Count(t.dims), 1);
            }) == at + " is missing");
      // one more and one less of each size
      for (int d = 0; d < 3; ++d) {
        for (int by : {-1, 1}) {
          if (!good.dims[size_t(d)] && by < 0) continue;
          if (d == 2 && !good.dims[1]) continue;
          Table t = good;
          t.dims[size_t(d)] += uint32_t(by);
          t.floats.resize(t.is_short ? 0 : Count(t.dims), 1.0f);
          t.shorts.resize(t.is_short ? Count(t.dims) : 0, 1);
          if (t.dims[1] == 0 && t.dims[2]) continue;
          CHECK(With(kind, [&](File& f) { f[name] = t; }) == at + (t.dims[0] ? " has the wrong sizes" : " is missing"));
        }
      }
    }
  }
  CHECK(tables == 11 + 3 + 23);
}

void TestNoNumberThatIsNone() {
  for (uint32_t kind : {kPeaks, kZack, kSea}) {
    for (const auto& [name, good] : Of(kind)) {
      if (good.is_short) continue;
      for (uint32_t row : {0u, good.dims[0] - 1}) {
        for (uint32_t column = 0; column < good.Columns(); ++column) {
          for (float v : {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity(),
                          -std::numeric_limits<float>::infinity()}) {
            CHECK(Set(kind, name.c_str(), row, column, v) ==
                  "motion.bin: table " + name + ", row " + std::to_string(row) + ": a value is no number");
          }
        }
      }
    }
  }
}

// Path names that no Windows code page but UTF-8 holds: a kana, an Arabic and a Thai letter and one outside the first 65536.
void TestAnyFolderName() {
  const std::u32string letters = {char32_t(0x3042), char32_t(0x0634), char32_t(0x0E01), char32_t(0x1F43A)};
  std::string utf8;
  for (const char32_t c : letters) {
    const int more = c < 0x800 ? 1 : c < 0x10000 ? 2 : 3;
    utf8.push_back(char((0xF0 << (3 - more)) | (c >> (6 * more))));
    for (int i = more - 1; i >= 0; --i) utf8.push_back(char(0x80 | ((c >> (6 * i)) & 0x3F)));
  }
  const fs::path parent = Dir().parent_path() / letters, stage = parent / letters;
  CHECK(doa4::Utf8(stage.filename()) == utf8);
  CHECK(doa4::Utf8(stage).ends_with(utf8 + char(fs::path::preferred_separator) + utf8));
#if defined(_WIN32)
  if (GetACP() != CP_UTF8) {  // these letters are the ones that path::string() cannot do
    bool threw = false;
    try {
      (void)stage.string();
    } catch (const std::system_error&) {
      threw = true;
    }
    CHECK(threw);
  }
#endif
  fs::remove_all(parent);
  fs::create_directories(stage);
  const auto put = [&](const std::string& bytes) {
    std::ofstream(stage / "motion.bin", std::ios::binary | std::ios::trunc).write(bytes.data(), std::streamsize(bytes.size()));
  };
  StageTables tables;
  std::string why;
  CHECK(!tables.Load(stage / "motion.bin", kZack, &why) && why == "there is no motion.bin in its folder");
  put("no motion file");
  CHECK(!tables.Load(stage / "motion.bin", kZack, &why) && why == "motion.bin: not a motion file");
  put(Bytes(Zack()));
  CHECK(tables.Load(stage / "motion.bin", kZack, &why) && why.empty() && tables.Has(kZack));
  fs::remove_all(parent);
}

void TestMeaning() {
  const auto bad = [](const char* table, int row, const char* what) {
    return std::string("motion.bin: table ") + table + ", row " + std::to_string(row) + ": " + what;
  };
  const char* const kRange = "a whole number is out of range";
  // no place, speed or size is anywhere near this
  const float most = 65536.0f, more = std::nextafter(most, 1e9f);
  CHECK(Set(kPeaks, "GlSuns", 1, 2, most) == "listed");
  CHECK(Set(kPeaks, "GlSuns", 1, 2, -most) == "listed");
  CHECK(Set(kPeaks, "GlSuns", 1, 2, more) == bad("GlSuns", 1, "a value is too large"));
  CHECK(Set(kPeaks, "GlSuns", 1, 2, -more) == bad("GlSuns", 1, "a value is too large"));
  // rabbit clips: 373 keys, at least two to a clip
  CHECK(Set(kPeaks, "BunnyClips", 6, 0, 365) == "listed");  // 365 + 8 keys
  CHECK(Set(kPeaks, "BunnyClips", 6, 0, 366) == bad("BunnyClips", 6, "its keys are not all there"));
  CHECK(Set(kPeaks, "BunnyClips", 0, 1, 373) == "listed");
  CHECK(Set(kPeaks, "BunnyClips", 0, 1, 374) == bad("BunnyClips", 0, kRange));
  CHECK(Set(kPeaks, "BunnyClips", 2, 1, 2) == "listed");
  CHECK(Set(kPeaks, "BunnyClips", 2, 1, 1) == bad("BunnyClips", 2, kRange));
  CHECK(Set(kPeaks, "BunnyClips", 2, 1, 2.5f) == bad("BunnyClips", 2, kRange));
  CHECK(Set(kPeaks, "BunnyClips", 2, 0, -1) == bad("BunnyClips", 2, kRange));
  CHECK(Set(kPeaks, "BunnyClips", 2, 0, 1e30f) == bad("BunnyClips", 2, "a value is too large"));
  CHECK(Set(kPeaks, "BunnyClips", 2, 2, 0) == bad("BunnyClips", 2, "it does not move"));
  CHECK(Set(kPeaks, "BunnyClips", 2, 2, -60) == bad("BunnyClips", 2, "it does not move"));
  // the rim goes to the right
  const float x3 = Peaks()["Gl1CliffRimPts"].F(3, 0);
  CHECK(Set(kPeaks, "Gl1CliffRimPts", 4, 0, x3 + 0.01f) == "listed");
  CHECK(Set(kPeaks, "Gl1CliffRimPts", 4, 0, x3) == bad("Gl1CliffRimPts", 4, "it is not to the right of the one before"));
  // the slope's edge leads away from the rim
  const char* const e = "Gl1SlopeEdge";
  const float z1 = Peaks()[e].F(1, 1);
  CHECK(Set(kPeaks, e, 2, 1, z1 + 0.01f) == "listed");
  CHECK(Set(kPeaks, e, 2, 1, z1) == bad(e, 2, "it is not beyond the one before"));
  CHECK(Set(kPeaks, e, 0, 1, z1) == bad(e, 1, "it is not beyond the one before"));
  // colours are bytes; a bone hangs on itself or on one before it
  const auto whole = [](const char* table, size_t place, int16_t v) {
    return With(kPeaks, [=](File& f) { f[table].shorts[place] = v; });
  };
  CHECK(whole("Gl2SparkColors", 23, 255) == "listed");
  CHECK(whole("Gl2SparkColors", 23, 256) == bad("Gl2SparkColors", 7, kRange));
  CHECK(whole("Gl2SparkColors", 0, -1) == bad("Gl2SparkColors", 0, kRange));
  CHECK(whole("RabbitParents", 14, 14) == "listed");
  CHECK(whole("RabbitParents", 14, 15) == bad("RabbitParents", 14, kRange));
  CHECK(whole("RabbitParents", 3, 4) == bad("RabbitParents", 3, kRange));
  CHECK(whole("RabbitParents", 3, -1) == bad("RabbitParents", 3, kRange));
  // the point a school chases moves
  CHECK(Set(kSea, "SeaFishMotion", 1, 0, 0.001f) == "listed");
  CHECK(Set(kSea, "SeaFishMotion", 1, 0, 0.0001f) == "listed");
  CHECK(Set(kSea, "SeaFishMotion", 1, 0, 0.00009f) == bad("SeaFishMotion", 1, "it does not move"));
  CHECK(Set(kSea, "SeaFishMotion", 0, 0, 1e-38f) == bad("SeaFishMotion", 0, "it does not move"));
  CHECK(Set(kSea, "SeaFishMotion", 1, 0, 0) == bad("SeaFishMotion", 1, "it does not move"));
  CHECK(Set(kSea, "SeaFishMotion", 0, 0, -1) == bad("SeaFishMotion", 0, "it does not move"));
  // what is left of a speed after a frame: a part of it
  for (const auto& [kind, table, column] : {std::tuple(kPeaks, "Gl2SparkDrag", 0u), std::tuple(kSea, "SpecialMotion", 0u),
                                            std::tuple(kSea, "SpecialMotion", 1u), std::tuple(kSea, "SpecialMotion", 2u)}) {
    CHECK(Set(kind, table, 0, column, 1.0f) == "listed");
    CHECK(Set(kind, table, 0, column, std::nextafter(1.0f, 2.0f)) == bad(table, 0, "it is no part of a speed"));
    CHECK(Set(kind, table, 0, column, 0.001f) == "listed");
    CHECK(Set(kind, table, 0, column, 0.0f) == bad(table, 0, "it is no part of a speed"));
  }
  // schools of fish
  const char* const s = "FishSchools";
  CHECK(Set(kSea, s, 20, 0, 17) == "listed");
  CHECK(Set(kSea, s, 20, 0, 18) == bad(s, 20, kRange));
  CHECK(Set(kSea, s, 20, 0, -1) == bad(s, 20, kRange));
  CHECK(Set(kSea, s, 20, 1, 24) == "listed");
  CHECK(Set(kSea, s, 20, 1, 25) == bad(s, 20, kRange));
  CHECK(Set(kSea, s, 20, 1, 1) == "listed");
  CHECK(Set(kSea, s, 20, 1, 0) == bad(s, 20, kRange));
  CHECK(Set(kSea, s, 0, 2, 145) == "listed");  // 4 points of 149
  CHECK(Set(kSea, s, 0, 2, 146) == bad(s, 0, "its path is not all there"));
  CHECK(Set(kSea, s, 0, 3, 149) == "listed");
  CHECK(Set(kSea, s, 0, 3, 150) == bad(s, 0, kRange));
  CHECK(Set(kSea, s, 0, 3, 3) == bad(s, 0, kRange));
  CHECK(Set(kSea, s, 0, 4, 71) == "listed");  // its one fish is the last of 72
  CHECK(Set(kSea, s, 0, 4, 72) == bad(s, 0, "its fish are more than its species has"));
  CHECK(Set(kSea, s, 0, 4, -1) == bad(s, 0, kRange));
  CHECK(Set(kSea, s, 0, 5, 0) == "listed");
  CHECK(Set(kSea, s, 0, 5, 3.99f) == "listed");
  CHECK(Set(kSea, s, 0, 5, 4) == bad(s, 0, "it does not start on its path"));
  CHECK(Set(kSea, s, 0, 5, -0.01f) == bad(s, 0, "it does not start on its path"));
  CHECK(With(kSea, [](File& f) { f["FishSpeciesCounts"].shorts[3] = 25; }) == bad(s, 21, "its fish are more than its species has"));
  CHECK(With(kSea, [](File& f) { f["FishSpeciesCounts"].shorts[3] = 0; }) == bad("FishSpeciesCounts", 3, kRange));
  CHECK(With(kSea, [](File& f) { f["FishSpeciesCounts"].shorts[3] = 913; }) == bad("FishSpeciesCounts", 3, kRange));
  CHECK(With(kSea, [](File& f) { f["FishSpeciesCounts"].shorts[3] = 912; }) == "listed");
  // sharks and the whale shark
  const char* const b = "BigSwimmers";
  CHECK(Set(kSea, b, 3, 0, 51) == "listed");  // 13 points of 64
  CHECK(Set(kSea, b, 3, 0, 52) == bad(b, 3, "its path is not all there"));
  CHECK(Set(kSea, b, 3, 1, 3) == bad(b, 3, kRange));
  CHECK(Set(kSea, b, 3, 1, 65) == bad(b, 3, kRange));
  CHECK(Set(kSea, b, 1, 3, 65535) == "listed");
  CHECK(Set(kSea, b, 1, 3, -65535) == "listed");
  CHECK(Set(kSea, b, 1, 3, 65536) == bad(b, 1, kRange));
  CHECK(Set(kSea, b, 1, 3, 0.5f) == bad(b, 1, kRange));
  for (uint32_t flag : {7u, 8u}) {
    CHECK(Set(kSea, b, 2, flag, 1) == "listed");
    CHECK(Set(kSea, b, 2, flag, 2) == bad(b, 2, kRange));
  }
  // a table this version does not know is no matter
  CHECK(With(kSea, [](File& f) { AddFloats(f, "Later", 2, 2); }) == "listed");
}

}  // namespace

int main() {
  TestEveryNumberLandsInItsField();
  TestNoGoodFile();
  TestSecondFile();
  TestEveryTableAndSize();
  TestNoNumberThatIsNone();
  TestAnyFolderName();
  TestMeaning();
  std::error_code ec;
  fs::remove_all(Dir().parent_path(), ec);
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
