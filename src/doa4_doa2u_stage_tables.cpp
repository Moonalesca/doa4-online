// The stages' number tables: from motion.bin into the structs of doa4_doa2u_stage_tables.h, with every check that the
// stage code relies on, so nothing has to be checked again while a stage runs.

#include "doa4_doa2u_stage_tables.h"

#include "doa4_doa2u_stage_motion.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <span>
#include <system_error>
#include <type_traits>
#include <utility>

namespace doa4::doa2u_stages {

namespace {

constexpr uint32_t kFrozenPeaks = 1, kZackIsland = 2, kAquarium = 3;
constexpr uintmax_t kMostBytes = 1u << 20;  // the largest real file has a fifteenth of it
constexpr float kMostSize = 65536.0f;       // of any float; the largest real one has a thirty-second of it
constexpr uint32_t kPathPoints = 4;         // what a curve through path points looks at, at once

// Reads the tables of one motion file. The first thing that is wrong is kept in `why`, and all reads after it give
// nothing, so the callers below go on without a test of their own and ask ok() at the end.
class Reader {
 public:
  explicit Reader(const Motion& motion) : motion_(motion) {}
  bool ok() const { return why.empty(); }

  void Fail(const char* table, const std::string& what) {
    if (ok()) why = std::string("table ") + table + what;
  }
  void FailRow(const char* table, size_t row, const char* what) { Fail(table, ", row " + std::to_string(row) + ": " + what); }

  std::span<const float> Floats(const char* table, uint32_t rows, uint32_t columns = 0) {
    const auto all = Sized(table, motion_.Floats(table), {rows, columns, 0});
    for (size_t i = 0; i < all.size(); ++i) {
      const size_t row = i / (columns ? columns : 1);
      if (!std::isfinite(all[i])) FailRow(table, row, "a value is no number");
      if (std::abs(all[i]) > kMostSize) FailRow(table, row, "a value is too large");
    }
    return ok() ? all : std::span<const float>();
  }

  std::span<const int16_t> Shorts(const char* table, uint32_t rows, uint32_t columns = 0, uint32_t layers = 0) {
    return Sized(table, motion_.Shorts(table), {rows, columns, layers});
  }

  // A float table whose rows are the records of `out`.
  template <typename Record, size_t N>
  void Records(const char* table, std::array<Record, N>& out) {
    static_assert(std::is_trivially_copyable_v<Record> && sizeof(Record) % sizeof(float) == 0);
    const auto all = Floats(table, uint32_t(N), uint32_t(sizeof(Record) / sizeof(float)));
    if (!all.empty()) std::memcpy(out.data(), all.data(), sizeof(out));
  }

  // A float table of one row, the record `out`.
  template <typename Record>
  void One(const char* table, Record& out) {
    std::array<Record, 1> row{};
    Records(table, row);
    out = row[0];
  }

  // The part of a speed that is left after a frame. The stage code takes powers of it.
  void PartOfSpeed(const char* table, float v) {
    if (!(v > 0.0f && v <= 1.0f)) FailRow(table, 0, "it is no part of a speed");
  }

  Shape Animal(const std::string& table, uint32_t poses, uint32_t points) {
    static_assert(sizeof(ShapePoint) == 3 * sizeof(int16_t));
    const auto all = Shorts(table.c_str(), poses, points, 3);
    Shape shape;
    if (all.empty()) return shape;
    shape.points = points;
    shape.all.resize(all.size() / 3);
    std::memcpy(shape.all.data(), all.data(), all.size_bytes());
    return shape;
  }

  // The whole number `v` of a mixed table, `from` to `to`; 0 when it is none of these.
  int32_t Whole(const char* table, size_t row, float v, int32_t from, int32_t to) {
    if (v >= float(from) && v <= float(to) && v == std::floor(v)) return int32_t(v);
    FailRow(table, row, "a whole number is out of range");
    return 0;
  }

  std::string why;

 private:
  template <typename T>
  std::span<const T> Sized(const char* table, std::span<const T> all, std::array<uint32_t, 3> dims) {
    if (all.empty()) Fail(table, " is missing");
    if (motion_.Dims(table) != dims) Fail(table, " has the wrong sizes");
    return ok() ? all : std::span<const T>();
  }

  const Motion& motion_;
};

void Read(Reader& r, FrozenPeaksTables& t) {
  const char* const clips = "BunnyClips";
  const auto rows = r.Floats(clips, kRabbitClips, 3);
  for (size_t i = 0; r.ok() && i < t.rabbit_clips.size(); ++i) {
    const auto row = rows.subspan(i * 3, 3);
    constexpr int32_t kKeys = int32_t(std::tuple_size_v<decltype(t.rabbit_keys)>);
    const int32_t offset = r.Whole(clips, i, row[0], 0, kKeys), count = r.Whole(clips, i, row[1], 2, kKeys);
    if (offset + count > kKeys) r.FailRow(clips, i, "its keys are not all there");
    if (!(row[2] > 0.0f)) r.FailRow(clips, i, "it does not move");
    t.rabbit_clips[i] = {uint16_t(offset), uint16_t(count), row[2]};
  }
  static_assert(sizeof(RabbitKey) == 53 * sizeof(int16_t) && sizeof(t.rabbit_keys) == 373 * sizeof(RabbitKey));
  const auto keys = r.Shorts("BunnyKeys", uint32_t(t.rabbit_keys.size()), 53);
  if (!keys.empty()) std::memcpy(t.rabbit_keys.data(), keys.data(), sizeof(t.rabbit_keys));
  r.Records("Gl1CliffRimPts", t.cliff_rim);
  for (size_t i = 1; i < t.cliff_rim.size(); ++i) {
    if (!(t.cliff_rim[i].x > t.cliff_rim[i - 1].x)) {
      r.FailRow("Gl1CliffRimPts", i, "it is not to the right of the one before");
    }
  }
  r.Records("Gl2Crystals", t.crystals);
  r.Records("Gl1SlopeEdge", t.slope_edge);
  for (size_t i = 1; i < t.slope_edge.size(); ++i) {
    if (!(t.slope_edge[i].z > t.slope_edge[i - 1].z)) r.FailRow("Gl1SlopeEdge", i, "it is not beyond the one before");
  }
  r.Records("GlSuns", t.suns);
  const auto colors = r.Shorts("Gl2SparkColors", uint32_t(t.spark_colors.size()), 3);
  for (size_t i = 0; r.ok() && i < colors.size(); ++i) {
    t.spark_colors[i / 3] = t.spark_colors[i / 3] << 8 | uint32_t(r.Whole("Gl2SparkColors", i / 3, colors[i], 0, 255));
  }
  const auto parents = r.Shorts("RabbitParents", kRabbitBones);
  for (size_t i = 0; r.ok() && i < parents.size(); ++i) {
    t.rabbit_parents[i] = uint8_t(r.Whole("RabbitParents", i, parents[i], 0, int32_t(i)));
  }
  r.Records("RabbitJoints", t.rabbit_joints);
  r.One("Gl2Skylight", t.skylight);
  r.One("Gl2SparkDrag", t.spark_drag);
  r.PartOfSpeed("Gl2SparkDrag", t.spark_drag);
}

void Read(Reader& r, ZackIslandTables& t) {
  r.Records("BcHeroCrowns", t.palm_crowns);
  r.Records("BcHeroTrunks", t.palm_trunks);
  r.One("BcSun", t.sun);
}

void ReadSchools(Reader& r, AquariumTables& t) {
  const char* const counts = "FishSpeciesCounts";
  const auto fish = r.Shorts(counts, kFishSpecies);
  for (size_t i = 0; r.ok() && i < fish.size(); ++i) {
    t.species_counts[i] = int16_t(r.Whole(counts, i, fish[i], 1, int32_t(kFishSchools * sea_fish::kMaxFish)));
  }
  const char* const table = "FishSchools";
  const auto rows = r.Floats(table, kFishSchools, 12);
  const int32_t points = int32_t(t.school_paths.size());
  for (size_t i = 0; r.ok() && i < t.schools.size(); ++i) {
    const auto row = rows.subspan(i * 12, 12);
    const int32_t species = r.Whole(table, i, row[0], 0, int32_t(kFishSpecies) - 1);
    const int32_t count = r.Whole(table, i, row[1], 1, int32_t(sea_fish::kMaxFish));
    const int32_t start = r.Whole(table, i, row[2], 0, points);
    const int32_t length = r.Whole(table, i, row[3], int32_t(kPathPoints), points);
    const int32_t copies = r.Whole(table, i, row[4], 0, INT16_MAX);
    if (start + length > points) r.FailRow(table, i, "its path is not all there");
    if (copies + count > t.species_counts[size_t(species)]) r.FailRow(table, i, "its fish are more than its species has");
    if (!(row[5] >= 0.0f && row[5] < float(length))) r.FailRow(table, i, "it does not start on its path");
    t.schools[i] = {uint8_t(species), uint8_t(count), uint16_t(start), uint16_t(length), uint16_t(copies), row[5],
                    row[6],           row[7],         row[8],          row[9],           row[10],          row[11]};
  }
  r.Records("FishSchoolPts", t.school_paths);
}

void ReadBigSwimmers(Reader& r, AquariumTables& t) {
  const char* const table = "BigSwimmers";
  const auto rows = r.Floats(table, kBigSwimmers, 9);
  const int32_t points = int32_t(t.big_paths.size());
  for (size_t i = 0; r.ok() && i < t.big_swimmers.size(); ++i) {
    const auto row = rows.subspan(i * 9, 9);
    const int32_t start = r.Whole(table, i, row[0], 0, points);
    const int32_t length = r.Whole(table, i, row[1], int32_t(kPathPoints), points);
    if (start + length > points) r.FailRow(table, i, "its path is not all there");
    const int32_t freq = r.Whole(table, i, row[3], -65535, 65535);
    const int32_t axis = r.Whole(table, i, row[7], 0, 1), can_roll = r.Whole(table, i, row[8], 0, 1);
    t.big_swimmers[i] = {uint16_t(start), uint16_t(length), row[2],        freq,             row[4],
                         row[5],          row[6],           uint8_t(axis), uint8_t(can_roll)};
  }
  r.Records("BigSwimmerPts", t.big_paths);
  for (size_t i = 0; i < kBigSwimmers; ++i) {
    const bool whale = i == kBigSwimmers - 1;
    const std::string animal = whale ? "MorphWhale" : "MorphShark" + std::to_string(i);
    t.big_bodies[i] = r.Animal(animal + "Body", kBigPoses, whale ? 355 : 186);
    t.big_caustics[i] = r.Animal(animal + "Caust", kBigPoses, whale ? 79 : 51);
  }
}

void Read(Reader& r, AquariumTables& t) {
  ReadSchools(r, t);
  ReadBigSwimmers(r, t);
  t.special_body = r.Animal("MorphSpecialBody", kSpecialPoses, 424);
  r.Records("SpecialWaypoints", t.special_waypoints);
  r.Records("JellyPos", t.jellyfish);
  r.Records("ChainAnchors", t.chain_anchors);
  std::array<sea_fish::MotionParams, 2> motion{};
  r.Records("SeaFishMotion", motion);
  for (size_t i = 0; r.ok() && i < motion.size(); ++i) {
    // The motion divides by it. A real one is far above this; below it the result would leave the range of a float.
    if (!(motion[i].point_speed >= 1e-4f)) r.FailRow("SeaFishMotion", i, "it does not move");
  }
  t.motion_open_water = motion[0];
  t.motion_under_glass = motion[1];
  r.One("SeaFishWag", t.fish_wag);
  r.One("SeaTunnel", t.tunnel);
  r.One("ChainMotion", t.chain_motion);
  r.One("SpecialMotion", t.special_motion);
  for (float part : {t.special_motion.drag, t.special_motion.brake, t.special_motion.idle_brake}) r.PartOfSpeed("SpecialMotion", part);
  const auto drift = r.Floats("SeaGodrayDrift", uint32_t(t.godray_drift.size()));
  std::copy(drift.begin(), drift.end(), t.godray_drift.begin());
}

// The parsed file of the stage folder, or nothing and the reason.
std::optional<Motion> ReadFile(const std::filesystem::path& path, std::string& why) {
  std::error_code ec;
  if (!std::filesystem::is_regular_file(path, ec)) {
    why = "there is no motion.bin in its folder";
    return std::nullopt;
  }
  const uintmax_t size = std::filesystem::file_size(path, ec);
  if (ec || size > kMostBytes) {
    why = ec ? "motion.bin cannot be read" : "motion.bin is too large";
    return std::nullopt;
  }
  std::vector<uint8_t> bytes(static_cast<size_t>(size));
  std::ifstream in(path, std::ios::binary);
  if (!in || (size && !in.read(reinterpret_cast<char*>(bytes.data()), std::streamsize(size)))) {
    why = "motion.bin cannot be read";
    return std::nullopt;
  }
  std::string error;
  auto motion = ParseMotion(std::move(bytes), &error);
  if (!motion) why = "motion.bin: " + error;
  return motion;
}

template <typename Tables>
bool Take(const Motion& motion, std::unique_ptr<const Tables>& into, std::string& why) {
  auto tables = std::make_unique<Tables>();
  Reader reader(motion);
  Read(reader, *tables);
  if (!reader.ok()) {
    why = "motion.bin: " + reader.why;
    return false;
  }
  if (!into) into = std::move(tables);
  return true;
}

}  // namespace

bool StageTables::Has(uint32_t kind) const {
  return (kind == kFrozenPeaks && frozen_peaks) || (kind == kZackIsland && zack_island) || (kind == kAquarium && aquarium);
}

bool StageTables::Load(const std::filesystem::path& motion_file, uint32_t kind, std::string* why) {
  std::string reason;
  bool good = false;
  if (kind < kFrozenPeaks || kind > kAquarium) {
    reason = "its stage data is of no kind this version knows";
  } else if (const auto motion = ReadFile(motion_file, reason)) {
    good = kind == kFrozenPeaks  ? Take(*motion, frozen_peaks, reason)
           : kind == kZackIsland ? Take(*motion, zack_island, reason)
                                 : Take(*motion, aquarium, reason);
  }
  if (why) *why = std::move(reason);
  return good;
}

}  // namespace doa4::doa2u_stages
