// Host test for putting Tatami back after a DOA2U stage (src/doa4_doa2u_stage_restore.h), on a made-up piece of game
// memory. Every value in it is made up.
#include "../../src/doa4_doa2u_stage_restore.h"

#include <cstdio>
#include <string>

using namespace doa4::doa2u_stages;
namespace g = doa4::doa2u_stages::guards;

static int checks = 0, failures = 0;
#define CHECK(c)                                          \
  do {                                                    \
    ++checks;                                             \
    if (!(c)) {                                           \
      ++failures;                                         \
      std::printf("FAILED line %d: %s\n", __LINE__, #c);  \
    }                                                     \
  } while (0)

namespace {

constexpr uint8_t kStage = 5u, kOther = 2u, kIdle = StageSwap::kIdle, kNone = StageSwap::kNone;
constexpr uint32_t kStageCount = 8u;
constexpr uint16_t kTpr = 0x0111u, kDat = 0x0112u, kOurTpr = 0x0221u, kOurDat = 0x0222u, kOurTpr2 = 0x0223u, kOurDat2 = 0x0224u;
constexpr uint32_t kSize = 0x20000u;
constexpr uint32_t kData[2] = {0x8000u, 0x9000u};  // the stage data of each slot
constexpr uint32_t kObjects[2] = {0x3000u, 0x3100u}, kOwnTable = 0x3200u, kCliffTable = 0x3300u;
constexpr uint32_t kOwnList = 0x4000u, kOurList = 0x4400u;
constexpr uint32_t kVb = 0x5000u, kVbData = 0x6000u, kArena = 0x10000u, kArenaSize = 0x10000u;
constexpr uint32_t kRule = 0x2F00u;

StagePlaces Places() {
  StagePlaces p;
  p.files = 0x100u;
  p.env = 0x200u;
  p.world_env = 0x600u;
  p.env_size = 24u;
  p.fog = 0xA00u;
  p.fog_size = 12u;
  p.objects = 0xC00u;
  p.slots = 0xD00u;
  p.active_slot = 0xD80u;
  p.slot_stage = 0xD84u;
  p.slot_data = 0xD88u;
  p.list_ptr = 0xE00u;
  p.list_count = 0xE04u;
  p.list_row = 0xE08u;
  p.list_entries = 0xE0Cu;
  p.list_shown = 0xE0Eu;
  p.slope_a = 0xE20u;
  p.slope_b = 0xE30u;
  return p;
}

bool Mapped(uint32_t at, uint32_t size) { return at < kSize && size <= kSize - at; }

struct World {
  std::vector<uint8_t> mem = std::vector<uint8_t>(kSize);
  uint8_t* base = mem.data();
  StageSwap s;
  StageWalls walls;
  VbufRing ring;

  World() {
    for (uint32_t i = 0; i < kSize; ++i) mem[i] = static_cast<uint8_t>(i * 7u + (i >> 8) * 13u);
    s.at = Places();
    s.stage = kStage;
    WriteBe16(base, s.FilesAt(kStage), kTpr);
    WriteBe16(base, s.FilesAt(kStage) + 2u, kDat);
    for (uint32_t i = 0; i < 2u; ++i) {
      g::WriteBe32(base, s.at.objects + (kStage * 2u + i) * 4u, kObjects[i]);
      g::WriteBe32(base, kObjects[i], kOwnTable);
      Slot(i, kIdle, kNone, kNone);
      g::WriteBe32(base, s.at.slot_data + i * 4u, 0u);
      base[s.at.slot_stage + i] = kNone;
    }
    base[s.at.active_slot] = 0u;
    base[s.at.slope_a] = base[s.at.slope_b] = 0u;
    GameMakesList();
    g::WriteBe32(base, kVb + VbufRing::kFetchOff, kVbData | 3u);
    ring.SetArena(kArena, kArenaSize);
    // what Install does
    s.tpr = ReadBe16(base, s.FilesAt(kStage));
    s.dat = ReadBe16(base, s.FilesAt(kStage) + 2u);
    s.valid = true;
    s.own_table = kOwnTable;
    s.cliff_table = kCliffTable;
    s.our_list = kOurList;
  }

  void Slot(uint32_t i, uint8_t state, uint8_t asked, uint8_t loaded) {
    base[s.SlotAt(i)] = state;
    base[s.SlotAt(i) + 2u] = asked;
    base[s.SlotAt(i) + 3u] = loaded;
  }
  uint8_t State(uint32_t i) const { return base[s.SlotAt(i)]; }
  uint8_t Asked(uint32_t i) const { return base[s.SlotAt(i) + 2u]; }
  uint8_t Loaded(uint32_t i) const { return base[s.SlotAt(i) + 3u]; }

  void GameMakesList() {
    g::WriteBe32(base, s.at.list_ptr, kOwnList);
    g::WriteBe32(base, s.at.list_count, 17u);
    g::WriteBe32(base, s.at.list_row, 4u);
    WriteBe16(base, s.at.list_entries, 14u);
    base[s.at.list_shown] = 3u;
  }
  uint32_t Row() const { return g::ReadBe32(base, s.at.list_row); }

  // The game's own request and loader, as far as they touch a slot (sub_82401640, sub_82401390, sub_823FBE18).
  uint8_t queue = 0u;  // 0x830ADBE8: something loads. The request sets it; Service runs only then, and overwrites it
  bool Request(uint32_t i, uint8_t id) {
    if (Asked(i) == id) return false;
    base[s.SlotAt(i) + 2u] = id;
    base[s.SlotAt(i)] = 0u;
    queue = 1u;
    return true;
  }
  uint16_t taken[2] = {};  // the file each slot was loaded from
  // The game's step: true while the slot loads.
  bool OwnStep(uint32_t i) {
    uint8_t& state = base[s.SlotAt(i)];
    if (state == kIdle) return false;
    if (state == 0u) base[s.SlotAt(i) + 3u] = kNone;
    if (state == 4u) taken[i] = ReadBe16(base, s.FilesAt(Asked(i)));
    if (state == 7u) {
      base[s.SlotAt(i) + 3u] = Asked(i);
      g::WriteBe32(base, s.at.slot_data + i * 4u, kData[i]);
      g::WriteBe32(base, kData[i] + 4u, taken[i] == kOurTpr || taken[i] == kOurTpr2 ? g::kD2ucMagic : 0x12345678u);
      state = kIdle;
      return false;
    }
    ++state;
    return true;
  }
  int asked_again = 0;
  // Once a frame: every slot's step through our hook, the results together are the new flag.
  void Service() {
    if (queue == 0u) return;
    uint64_t busy = 0u;
    for (uint32_t i = 0; i < 2u; ++i) {
      const uint8_t want = Asked(i), prio = base[s.SlotAt(i) + 1u];
      busy |= StepSlotLoad(
          base, s, i, kStageCount,
          [&](uint8_t id, uint8_t priority) {
            CHECK(id == want && priority == prio);
            CHECK(Request(i, id));
            ++asked_again;
          },
          [&] { return OwnStep(i) ? uint64_t(1) : uint64_t(0); });
    }
    queue = static_cast<uint8_t>(busy);
  }
  void LoadAll(uint32_t i) {
    for (int n = 0; n < 40 && State(i) != kIdle; ++n) Service();
    CHECK(State(i) == kIdle);
  }
  void Pick(uint32_t i) {
    base[s.at.active_slot] = static_cast<uint8_t>(i);
    base[s.at.slot_stage + i] = kStage;
  }

  // ---- what the stage code does while one of our stages runs ----
  void OurFiles() { s.SetFiles(base, kOurTpr, kOurDat); }
  void OurLight() {
    s.KeepRows(base);
    std::memset(base + s.EnvAt(kStage), 0xA1, s.at.env_size);
    std::memset(base + s.WorldEnvAt(kStage), 0xA2, s.at.env_size);
    std::memset(base + s.FogAt(kStage), 0xA3, s.at.fog_size);
  }
  void OurCards() {
    s.KeepList(base);
    s.ShowList(base, 20u, 17u, 5u);
  }
  // A Frozen Peaks tier with twelve edges: six of a snowman and three of the rim.
  void OurWalls(uint32_t data) {
    const uint32_t sec = data + 0x100u, p3 = sec + 0x40u, p4 = sec + 0x140u;
    g::WriteBe32(base, data + 0x04u, g::kD2ucMagic);
    g::WriteBe32(base, data + 0x08u, 0x100u);
    g::WriteBe32(base, data + 0x14u, 12u);
    g::WriteBe32(base, data + 0x34u, 0u);
    g::WriteBe32(base, data + 0x38u, g::kKindFrozenPeaks);
    g::WriteBe32(base, sec + 0x0Cu, 0x40u);
    g::WriteBe32(base, sec + 0x10u, 0x140u);
    for (uint32_t i = 0; i < 36u; ++i) g::WriteBeFloat(base, p3 + i * 4u, float(i) * 0.5f - 3.0f);
    walls.source = walls.rim_source = {data, data, 12u, p3, p4};
    walls.p3 = p3;
    walls.p4 = p4;
    walls.ne = 12u;
    walls.snowman.edge_start = walls.snowman.vert_start = 6u;
    walls.snowman.edge_count = walls.snowman.vert_count = 6u;
    for (uint32_t i = 0; i < 6u; ++i) {
      walls.snowman.orig_mat11.push_back(base[p4 + (6u + i) * 12u + 11u]);
      for (uint32_t k = 0; k < 3u; ++k) walls.snowman.orig_verts.push_back(g::ReadBeFloat(base, p3 + (6u + i) * 12u + k * 4u));
    }
    walls.rim_p4 = p4;
    walls.rim_ne = 12u;
    for (uint32_t i = 0; i < 3u; ++i) {
      RimEdge e;
      e.edge_idx = i;
      std::memcpy(e.orig_bytes, base + p4 + i * 12u, 12u);
      walls.rim.push_back(e);
    }
  }
  void BreakWalls() {
    CHECK(walls.Set(base, walls.snowman, false, Mapped));
    CHECK(walls.SetRim(base, false, Mapped));
  }
  void OurBuffers() { CHECK(ring.Add(base, kVb, kVbData, 256u)); }

  PutBack Restore() { return PutTatamiBack(base, s, walls, ring, Mapped); }
  // The whole block, without the ring's own memory: that is ours, and the game never reads it by itself.
  std::vector<uint8_t> Block() const { return {mem.begin(), mem.begin() + kArena}; }
};

void NothingChangedNothingWritten() {
  World w;
  const auto before = w.mem;
  CHECK(!w.Restore().Any());
  CHECK(w.mem == before);
  // a real Tatami in a slot is not ours
  w.Request(0u, kStage);
  w.LoadAll(0u);
  w.Pick(0u);
  const auto loaded = w.mem;
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
  CHECK(!w.Restore().Any());
  CHECK(w.mem == loaded);
}

void NeverInstalled() {
  World w;
  w.OurFiles();
  w.s.valid = false;
  const auto before = w.mem;
  CHECK(!w.Restore().Any());
  CHECK(w.mem == before);
  CHECK(!PutTatamiBack(nullptr, w.s, w.walls, w.ring, Mapped).Any());
}

// Each change alone, then all of them: the whole block is as it was, and a second call writes nothing.
void EachChangeIsPutBack() {
  for (int only = 0; only <= 7; ++only) {
    World w;
    w.OurWalls(kData[1]);
    const auto before = w.Block();
    const bool all = only == 7;
    if (all || only == 0) w.OurFiles();
    if (all || only == 1) {
      w.OurLight();
      w.OurLight();  // in every picture: only the first time finds Tatami's own
    }
    if (all || only == 2) CHECK(w.s.SetTable(w.base, true));
    if (all || only == 3) w.BreakWalls();
    if (all || only == 4) w.OurBuffers();
    if (all || only == 5) w.s.SlopeOn(w.base);
    if (all || only == 6) w.OurCards();
    CHECK(w.Block() != before);
    const PutBack done = w.Restore();
    CHECK(done.Any());
    CHECK(done.files == (all || only == 0));
    CHECK(done.light == (all || only == 1));
    CHECK(done.table == (all || only == 2));
    CHECK(done.walls == (all || only == 3));
    CHECK(done.buffers == (all || only == 4));
    CHECK(done.slope == (all || only == 5));
    CHECK(done.list == (all || only == 6));
    CHECK(done.slots_dropped == 0u && done.slots_loading == 0u);
    CHECK(w.Block() == before);
    const auto once = w.mem;
    CHECK(!w.Restore().Any());
    CHECK(w.mem == once);
  }
}

// What the game wrote itself in the meantime is not overwritten by a second call.
void LaterValuesOfTheGameStay() {
  World w;
  w.OurFiles();
  w.OurLight();
  w.s.SlopeOn(w.base);
  w.OurCards();
  w.Restore();
  w.base[w.s.EnvAt(kStage) + 3u] = 0x77u;  // the game does this in every picture of Tatami
  w.base[w.s.at.slope_a] = w.base[w.s.at.slope_b] = 1u;
  WriteBe16(w.base, w.s.at.list_entries, 9u);
  const auto now = w.mem;
  CHECK(!w.Restore().Any());
  CHECK(w.mem == now);
  // and the next stage of ours keeps the values of now, not those of the first time
  w.OurLight();
  w.Restore();
  CHECK(w.mem == now);
}

// Values that the game changed while ours stood there: the game has made its own list, or another stage's variant.
void TheGameWasFaster() {
  World w;
  w.OurCards();
  w.GameMakesList();
  g::WriteBe32(w.base, w.s.at.list_row, 13u);
  w.s.SlopeOn(w.base);
  w.base[w.s.at.slope_a] = 0u;
  const auto now = w.mem;
  CHECK(!w.Restore().Any());
  CHECK(w.mem == now);
}

void TheCursorOfTheList() {
  World w;
  w.OurCards();
  g::WriteBe32(w.base, w.s.at.list_row, 15u);  // on one of our three cards behind the game's 14
  CHECK(w.Restore().list);
  CHECK(w.Row() == 4u);  // never behind the end of the game's list
  // back on the page: our cards again, and the cursor where it was
  w.OurCards();
  CHECK(w.s.ListIsOurs(w.base) && w.Row() == 15u);
  // on one of the game's own cards it stays there both times
  g::WriteBe32(w.base, w.s.at.list_row, 13u);
  w.Restore();
  CHECK(w.Row() == 13u);
  w.OurCards();
  CHECK(w.Row() == 13u);
  // the first card of ours is the first row the game does not have
  g::WriteBe32(w.base, w.s.at.list_row, 14u);
  w.Restore();
  CHECK(w.Row() == 13u);
}

void SlotIdleWithOurStage() {
  World w;
  w.OurFiles();
  CHECK(w.Request(0u, kStage));
  w.LoadAll(0u);
  w.Pick(0u);
  CHECK(w.taken[0] == kOurTpr);
  CHECK(w.s.OurStageLoaded(w.base, Mapped));
  CHECK(w.s.FindSlot(w.base, kStage, false) == 0);  // "fight again" finds it
  // the trap: the ids alone are not enough
  w.s.SetFiles(w.base, kTpr, kDat);
  CHECK(!w.Request(0u, kStage));

  const PutBack done = w.Restore();
  CHECK(done.slots_dropped == 1u && done.slots_loading == 0u);
  // still loaded and drawn: nothing was freed
  CHECK(w.State(0u) == kIdle && w.Loaded(0u) == kStage && w.Asked(0u) == kNone);
  CHECK(w.s.OurStageLoaded(w.base, Mapped));
  // but nobody gets it as Tatami
  CHECK(w.s.FindSlot(w.base, kStage, false) == -1);
  CHECK(w.s.FindSlot(w.base, kStage, true) == -1);
  CHECK(!w.Restore().Any());
  // a request by number alone, as the replay start makes it, loads Tatami into that very slot
  CHECK(w.Request(0u, kStage));
  w.LoadAll(0u);
  CHECK(w.taken[0] == kTpr);
  CHECK(!w.s.OurStageLoaded(w.base, Mapped) && !w.s.AnySlotIsOurs(w.base));
  CHECK(w.s.FindSlot(w.base, kStage, false) == 0);
  CHECK(!w.Restore().Any());
}

void SlotIdleWithAnotherStage() {
  World w;
  w.OurFiles();
  w.Request(1u, kStage);
  w.LoadAll(1u);
  w.Request(0u, kOther);
  w.LoadAll(0u);
  const auto slot0 = std::vector<uint8_t>(w.base + w.s.SlotAt(0u), w.base + w.s.SlotAt(0u) + 12u);
  CHECK(w.Restore().slots_dropped == 2u);  // slot 1 only
  CHECK(slot0 == std::vector<uint8_t>(w.base + w.s.SlotAt(0u), w.base + w.s.SlotAt(0u) + 12u));
  CHECK(w.s.FindSlot(w.base, kOther, false) == 0);
  // our stage's slot taken by another stage is not ours any more
  w.Request(1u, kOther);
  w.LoadAll(1u);
  CHECK(!w.s.AnySlotIsOurs(w.base));
}

// A slot that loads, stopped at every step: nothing is written, and Tatami is what arrives. Nothing else loads, so only this
// slot's own result keeps the queue going.
void SlotStillLoading() {
  for (uint32_t i = 0u; i < 2u; ++i) {
    for (uint8_t at = 0u; at <= 7u; ++at) {
      World w;
      w.OurFiles();
      w.base[w.s.SlotAt(i) + 1u] = 3u;
      CHECK(w.Request(i, kStage));
      while (w.State(i) != at) w.Service();
      const auto slot = std::vector<uint8_t>(w.base + w.s.SlotAt(i), w.base + w.s.SlotAt(i) + 12u);
      const PutBack done = w.Restore();
      CHECK(done.files && done.slots_dropped == 0u);
      CHECK(done.slots_loading == (at >= 4u ? 1u << i : 0u));  // before that it has taken no file yet
      CHECK(slot == std::vector<uint8_t>(w.base + w.s.SlotAt(i), w.base + w.s.SlotAt(i) + 12u));
      w.Service();
      CHECK(w.asked_again == (at >= 5u ? 1 : 0));  // our files are in: the very next step starts again
      CHECK(at < 5u || w.State(i) < 4u);
      CHECK(w.queue == 1u);  // it still loads, and the game must hear so
      w.LoadAll(i);
      CHECK(w.queue == 0u);
      CHECK(w.taken[i] == kTpr && w.Loaded(i) == kStage);
      CHECK(!w.s.AnySlotIsOurs(w.base));
      CHECK(!w.Restore().Any());
    }
  }
}

// One of our stages to another: the same number, other files.
void OurStageToAnotherOfOurs() {
  World w;
  w.OurFiles();
  w.Request(0u, kStage);
  w.LoadAll(0u);
  w.s.SetFiles(w.base, kOurTpr2, kOurDat2);
  CHECK(w.s.FindSlot(w.base, kStage, true) == -1);
  CHECK(w.Request(0u, kStage));
  w.LoadAll(0u);
  CHECK(w.taken[0] == kOurTpr2);
  CHECK(w.s.FindSlot(w.base, kStage, true) == 0);
}

// The gate closes in the middle of a fight on our stage, with everything of ours in use.
void GateClosesInAFight() {
  World w;
  w.OurFiles();
  w.Request(0u, kStage);
  w.LoadAll(0u);
  w.Pick(0u);
  w.OurWalls(kData[0]);
  const auto before = w.Block();
  // the same moment without our stage: Tatami's own files, and the slot no longer names it
  auto want = before;
  want[w.s.SlotAt(0u) + 2u] = kNone;
  WriteBe16(want.data(), w.s.FilesAt(kStage), kTpr);
  WriteBe16(want.data(), w.s.FilesAt(kStage) + 2u, kDat);

  w.OurCards();
  w.OurLight();
  w.s.SetTable(w.base, true);
  w.BreakWalls();
  w.OurBuffers();
  w.s.SlopeOn(w.base);
  const PutBack done = w.Restore();
  CHECK(done.files && done.light && done.table && done.walls && done.buffers && done.slope && done.list);
  CHECK(done.slots_dropped == 1u);
  CHECK(w.Block() == want);
  CHECK(w.s.OurStageLoaded(w.base, Mapped));  // it is still what the scene shows
  const auto once = w.mem;
  CHECK(!w.Restore().Any());
  CHECK(w.mem == once);
  // the match that follows asks the finder, then loads into the other slot
  CHECK(w.s.FindSlot(w.base, kStage, true) == -1);
  CHECK(w.Request(1u, kStage));
  w.LoadAll(1u);
  w.Pick(1u);
  CHECK(w.taken[1] == kTpr && w.s.FindSlot(w.base, kStage, true) == 1);
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
}

// Walls whose stage is gone: its memory holds something else by now.
void WallsOfAStageThatIsGone() {
  World w;
  w.OurWalls(kData[0]);
  w.BreakWalls();
  g::WriteBe32(w.base, kData[0] + 0x04u, 0x12345678u);
  const auto now = w.mem;
  CHECK(!w.Restore().Any());
  CHECK(w.mem == now);
}

// The game had not filled in an edge's active class (its byte 11) when the rim was noted: the edge's own class counts.
void RimEdgeWithoutActiveClass() {
  World w;
  const uint32_t edge = kData[0] + 0x100u + 0x140u;
  w.base[edge + 7u] = 0x26u;
  w.base[edge + 11u] = 0u;
  w.OurWalls(kData[0]);
  CHECK(w.walls.SetRim(w.base, false, Mapped));
  CHECK(w.base[edge + 7u] == 0u);
  CHECK(w.Restore().walls);
  CHECK(w.base[edge + 7u] == 0x26u && w.base[edge + 11u] == 0x26u);
}

void OnlyALoadedStageIsOurs() {
  World w;
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
  w.OurFiles();  // the change of files alone is no loaded stage
  w.Pick(0u);
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
  w.Request(0u, kStage);
  for (int i = 0; i < 6; ++i) {
    CHECK(!w.s.OurStageLoaded(w.base, Mapped));
    w.Service();
  }
  w.LoadAll(0u);
  CHECK(w.s.OurStageLoaded(w.base, Mapped));
  w.base[w.s.SlotAt(0u)] = 3u;  // the next stage is on its way into this slot
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
  w.base[w.s.SlotAt(0u)] = kIdle;
  CHECK(w.s.OurStageLoaded(w.base, Mapped));
  w.base[w.s.at.slot_stage] = kOther;
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
  w.base[w.s.at.slot_stage] = kStage;
  w.base[w.s.at.active_slot] = 1u;
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
  w.base[w.s.at.active_slot] = 0xFFu;
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
  w.base[w.s.at.active_slot] = 0u;
  g::WriteBe32(w.base, w.s.at.slot_data, 0u);
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
  g::WriteBe32(w.base, w.s.at.slot_data, kSize);  // not mapped
  CHECK(!w.s.OurStageLoaded(w.base, Mapped));
}

void NoReplayOfOurStage() {
  World w;
  w.base[kRule] = 2u;
  const auto before = w.mem;
  int calls = 0;
  uint8_t seen = 0u;
  const auto look = [&] { ++calls; seen = w.base[kRule]; };
  // on ours: the value stands for the length of the call
  ReplayOffer r = WithoutReplayOffer(w.base, kRule, true, look);
  CHECK(calls == 1 && seen == kNoReplay);
  CHECK(r.before == 2u && r.during == kNoReplay && r.after == 2u && !r.changed_by_game);
  CHECK(w.mem == before);
  // on any other stage the game sees and keeps its own
  r = WithoutReplayOffer(w.base, kRule, false, look);
  CHECK(calls == 2 && seen == 2u && r.before == 2u && r.during == 2u && r.after == 2u && !r.changed_by_game);
  CHECK(w.mem == before);
  // a value the call wrote stays, on ours and on others
  for (const bool ours : {true, false}) {
    w.base[kRule] = 2u;
    r = WithoutReplayOffer(w.base, kRule, ours, [&] { w.base[kRule] = 3u; });
    CHECK(w.base[kRule] == 3u && r.after == 3u && r.changed_by_game == ours);
  }
}

// Tatami's rows get our light while our stage is on its way or shown, and never again once it has gone. The game leaves the
// stage's number and the address of its data as they were when it empties the slots (the way back from Stage Select).
void OurLightOnlyForOurStage() {
  World w;
  CHECK(!w.s.LightIsOurs(w.base, Mapped));
  w.OurFiles();  // picked, not loaded yet
  CHECK(w.s.LightIsOurs(w.base, Mapped));
  w.Request(0u, kStage);
  w.LoadAll(0u);
  w.Pick(0u);
  CHECK(w.s.LightIsOurs(w.base, Mapped));
  w.OurLight();
  CHECK(w.Restore().light);
  CHECK(w.s.LightIsOurs(w.base, Mapped));  // put back, and still the one that is drawn
  w.base[w.s.SlotAt(0u) + 3u] = kNone;     // emptied
  CHECK(w.s.OurStageLoaded(w.base, Mapped) == false);
  CHECK(w.base[w.s.at.slot_stage] == kStage && g::ReadBe32(w.base, kData[0] + 4u) == g::kD2ucMagic);
  CHECK(!w.s.LightIsOurs(w.base, Mapped));
  w.Request(0u, kStage);  // Tatami itself
  w.LoadAll(0u);
  w.Pick(0u);
  CHECK(!w.s.LightIsOurs(w.base, Mapped));

  World never;  // before Install, or with files that could not be read
  never.s.valid = false;
  CHECK(!never.s.LightIsOurs(never.base, Mapped));
}

// Review Focus #4: rewind from GL2 (active_tier=1, crystal[0] broken, rim ON) back to GL1
// (active_tier=0, rim OFF, snowman OFF, crystal[0] intact). SyncFromSnap must restore guest
// edge bytes and wall flags cleanly even when host .off booleans or guest bytes diverge.
void SyncWallsAcrossTierRollback() {
  World w;
  const uint32_t data = kData[0];
  const uint32_t sec = data + 0x100u, p3 = sec + 0x40u, p4 = sec + 0x140u;
  g::WriteBe32(w.base, data + 0x04u, g::kD2ucMagic);
  g::WriteBe32(w.base, data + 0x08u, 0x100u);
  g::WriteBe32(w.base, data + 0x14u, 15u);
  g::WriteBe32(w.base, data + 0x34u, 0u);
  g::WriteBe32(w.base, data + 0x38u, g::kKindFrozenPeaks);
  g::WriteBe32(w.base, sec + 0x0Cu, 0x40u);
  g::WriteBe32(w.base, sec + 0x10u, 0x140u);
  for (uint32_t i = 0; i < 45u; ++i) g::WriteBeFloat(w.base, p3 + i * 4u, float(i) * 0.5f - 4.0f);
  for (uint32_t i = 0; i < 15u; ++i) {
    w.base[p4 + i * 12u + 7u] = uint8_t(0x21u + i);
    w.base[p4 + i * 12u + 11u] = uint8_t(0x21u + i);
  }
  w.walls.source = w.walls.rim_source = {data, data, 15u, p3, p4};
  w.walls.p3 = p3;
  w.walls.p4 = p4;
  w.walls.ne = 15u;
  auto init_prop = [&](PropWall& pw, uint32_t start, uint32_t count) {
    pw.edge_start = pw.vert_start = start;
    pw.edge_count = pw.vert_count = count;
    for (uint32_t i = 0; i < count; ++i) {
      pw.orig_mat11.push_back(w.base[p4 + (start + i) * 12u + 11u]);
      for (uint32_t k = 0; k < 3u; ++k) pw.orig_verts.push_back(g::ReadBeFloat(w.base, p3 + (start + i) * 12u + k * 4u));
    }
  };
  init_prop(w.walls.snowman, 6u, 3u);
  init_prop(w.walls.crystals[0], 9u, 3u);
  init_prop(w.walls.crystals[1], 12u, 3u);
  w.walls.rim_p4 = p4;
  w.walls.rim_ne = 15u;
  for (uint32_t i = 0; i < 3u; ++i) {
    RimEdge e;
    e.edge_idx = i;
    std::memcpy(e.orig_bytes, w.base + p4 + i * 12u, 12u);
    w.walls.rim.push_back(e);
  }

  // Record GL1 snapshot: rim OFF, snowman OFF, crystals ON.
  RollbackSnap gl1_snap{};
  gl1_snap.active = true;
  gl1_snap.active_stage_kind = 1u;
  gl1_snap.active_tier = 0u;
  gl1_snap.walls_snowman_off = true;
  gl1_snap.walls_rim_off = true;
  gl1_snap.walls_crystal_off = {false, false, false, false, false};

  // Advance to GL2: rim back ON, snowman back ON, crystal[0] broken (OFF).
  CHECK(w.walls.Set(w.base, w.walls.snowman, false, Mapped));
  CHECK(w.walls.SetRim(w.base, false, Mapped));
  CHECK(w.walls.Set(w.base, w.walls.snowman, true, Mapped));
  CHECK(w.walls.SetRim(w.base, true, Mapped));
  CHECK(w.walls.Set(w.base, w.walls.crystals[0], false, Mapped));
  CHECK(!w.walls.rim_off && !w.walls.snowman.off && w.walls.crystals[0].off);
  CHECK(w.base[p4 + 9u * 12u + 11u] == 0u);

  // Sync back to GL1 snapshot: rim OFF, snowman OFF, crystal[0] back ON.
  CHECK(w.walls.SyncFromSnap(w.base, gl1_snap, Mapped));
  CHECK(w.walls.rim_off && w.walls.snowman.off && !w.walls.crystals[0].off);
  CHECK(w.base[p4 + 0u * 12u + 7u] == 0u && w.base[p4 + 0u * 12u + 11u] == 0u);
  CHECK(w.base[p4 + 6u * 12u + 11u] == 0u);
  CHECK(w.base[p4 + 9u * 12u + 11u] == w.walls.crystals[0].orig_mat11[0]);
  CHECK(g::ReadBeFloat(w.base, p3 + 9u * 12u) == w.walls.crystals[0].orig_verts[0]);

  // Second call is a no-op when guest bytes already match.
  CHECK(!w.walls.SyncFromSnap(w.base, gl1_snap, Mapped));

  // Even if host .off says crystal[0] is ON while guest bytes were zeroed, SyncFromSnap repairs guest bytes.
  w.base[p4 + 9u * 12u + 11u] = 0u;
  CHECK(w.walls.SyncFromSnap(w.base, gl1_snap, Mapped));
  CHECK(w.base[p4 + 9u * 12u + 11u] == w.walls.crystals[0].orig_mat11[0]);

  // Even if host .off says rim is ON while guest rim edge was zeroed, SyncFromSnap repairs guest bytes.
  RollbackSnap rim_on_snap = gl1_snap;
  rim_on_snap.walls_rim_off = false;
  CHECK(w.walls.SyncFromSnap(w.base, rim_on_snap, Mapped));
  CHECK(!w.walls.rim_off && w.base[p4 + 0u * 12u + 7u] == 0x21u && w.base[p4 + 0u * 12u + 11u] == 0x21u);
  std::memset(w.base + p4, 0, 12u);
  CHECK(w.walls.SyncFromSnap(w.base, rim_on_snap, Mapped));
  CHECK(w.base[p4 + 0u * 12u + 7u] == 0x21u && w.base[p4 + 0u * 12u + 11u] == 0x21u);
}

// Fix Round 1 (#1): Switching GL1 <-> GL2 must preserve immutable original PropWall backups
// across ForgetProps() within the same D2UC buffer so re-installing a tier whose snowman or
// crystal was disabled/parked does not overwrite orig_mat11/orig_verts with 0 / {9999,-500,9999}.
void PropBackupSurvivesTierSwitch() {
  World w;
  const uint32_t dat = kData[0];
  const uint32_t tier1_off = 0x1000u;
  const uint32_t blk1 = dat + tier1_off;
  auto init_d2uc_block = [&](uint32_t blk, uint32_t ne, uint32_t mat_base) {
    const uint32_t sec = blk + 0x100u, p3 = sec + 0x40u, p4 = sec + 0x200u;
    g::WriteBe32(w.base, blk + 0x04u, g::kD2ucMagic);
    g::WriteBe32(w.base, blk + 0x08u, 0x100u);
    g::WriteBe32(w.base, blk + 0x14u, ne);
    g::WriteBe32(w.base, blk + 0x34u, blk == dat ? tier1_off : 0u);
    g::WriteBe32(w.base, blk + 0x38u, g::kKindFrozenPeaks);
    g::WriteBe32(w.base, sec + 0x0Cu, 0x40u);
    g::WriteBe32(w.base, sec + 0x10u, 0x200u);
    for (uint32_t i = 0; i < ne * 3u; ++i) {
      g::WriteBeFloat(w.base, p3 + i * 4u, float(i) * 0.25f + float(mat_base) * 0.01f);
    }
    for (uint32_t i = 0; i < ne; ++i) {
      w.base[p4 + i * 12u + 7u] = uint8_t(mat_base + i);
      w.base[p4 + i * 12u + 11u] = uint8_t(mat_base + i);
    }
    return guards::WallSource{dat, blk, ne, p3, p4};
  };
  auto snap_prop = [&](PropWall& pw, const guards::WallSource& src, uint32_t e0, uint32_t ec) {
    pw.edge_start = pw.vert_start = e0;
    pw.edge_count = pw.vert_count = ec;
    pw.orig_mat11.resize(ec);
    pw.orig_verts.resize(ec * 3u);
    for (uint32_t i = 0; i < ec; ++i) {
      pw.orig_mat11[i] = w.base[src.p4 + (e0 + i) * 12u + 11u];
      for (uint32_t k = 0; k < 3u; ++k) {
        pw.orig_verts[i * 3u + k] = g::ReadBeFloat(w.base, src.p3 + (e0 + i) * 12u + k * 4u);
      }
    }
  };
  auto bind_source = [&](const guards::WallSource& src) {
    w.walls.source = src;
    w.walls.p3 = src.p3;
    w.walls.p4 = src.p4;
    w.walls.ne = src.n_edges;
  };

  // 1. Load GL1 with intact snowman (6 edges at ne - 6), save expected originals, then park snowman (15/16 rounds).
  const guards::WallSource s_gl1 = init_d2uc_block(dat, 12u, 0x21u);
  const guards::WallSource s_gl2 = init_d2uc_block(blk1, 30u, 0x41u);
  bind_source(s_gl1);
  snap_prop(w.walls.snowman, s_gl1, 6u, 6u);
  const std::vector<uint8_t> sm_mat = w.walls.snowman.orig_mat11;
  const std::vector<float> sm_verts = w.walls.snowman.orig_verts;
  CHECK(sm_mat[0] == 0x27u);
  CHECK(w.walls.Set(w.base, w.walls.snowman, false, Mapped));
  CHECK(w.base[s_gl1.p4 + 6u * 12u + 11u] == 0u);
  CHECK(g::ReadBeFloat(w.base, s_gl1.p3 + 6u * 12u) == 9999.0f);

  // 2. Switch GL1 -> GL2: cache GL1 props before ForgetProps(), snapshot intact GL2 crystals, then break crystal[0].
  w.walls.CacheActiveProps();
  w.walls.ForgetProps();
  bind_source(s_gl2);
  CHECK(!w.walls.RestoreCachedProps(s_gl2));
  for (uint32_t ci = 0; ci < 5u; ++ci) snap_prop(w.walls.crystals[ci], s_gl2, ci * 6u, 6u);
  const std::vector<uint8_t> c0_mat = w.walls.crystals[0].orig_mat11;
  const std::vector<float> c0_verts = w.walls.crystals[0].orig_verts;
  CHECK(c0_mat[0] == 0x41u);
  CHECK(w.walls.Set(w.base, w.walls.crystals[0], false, Mapped));
  CHECK(w.base[s_gl2.p4 + 11u] == 0u);
  CHECK(g::ReadBeFloat(w.base, s_gl2.p3) == 9999.0f);

  // 3. Roll back GL2 -> GL1 while GL1 snowman guest RAM is STILL parked.
  w.walls.CacheActiveProps();
  w.walls.ForgetProps();
  bind_source(s_gl1);
  CHECK(w.walls.RestoreCachedProps(s_gl1));
  CHECK(w.walls.snowman.orig_mat11 == sm_mat);
  CHECK(w.walls.snowman.orig_verts == sm_verts);
  RollbackSnap gl1_off_snap{};
  gl1_off_snap.active = true;
  gl1_off_snap.active_stage_kind = 1u;
  gl1_off_snap.active_tier = 0u;
  gl1_off_snap.walls_snowman_off = true;
  w.walls.SyncFromSnap(w.base, gl1_off_snap, Mapped);
  CHECK(w.walls.snowman.off && w.base[s_gl1.p4 + 6u * 12u + 11u] == 0u);

  // 4. Round 2 spawns snowman: restoring it MUST put back original non-zero mat11 and vertices!
  CHECK(w.walls.Set(w.base, w.walls.snowman, true, Mapped));
  CHECK(!w.walls.snowman.off);
  for (uint32_t i = 0; i < 6u; ++i) {
    CHECK(w.base[s_gl1.p4 + (6u + i) * 12u + 11u] == sm_mat[i]);
    for (uint32_t k = 0; k < 3u; ++k) {
      CHECK(g::ReadBeFloat(w.base, s_gl1.p3 + (6u + i) * 12u + k * 4u) == sm_verts[i * 3u + k]);
    }
  }

  // 5. Symmetric check: re-install GL2 while crystal[0] guest RAM is STILL parked.
  w.walls.CacheActiveProps();
  w.walls.ForgetProps();
  bind_source(s_gl2);
  CHECK(w.walls.RestoreCachedProps(s_gl2));
  CHECK(w.walls.crystals[0].orig_mat11 == c0_mat);
  CHECK(w.walls.crystals[0].orig_verts == c0_verts);
  RollbackSnap gl2_off_snap{};
  gl2_off_snap.active = true;
  gl2_off_snap.active_stage_kind = 1u;
  gl2_off_snap.active_tier = 1u;
  gl2_off_snap.walls_crystal_off = {true, false, false, false, false};
  w.walls.SyncFromSnap(w.base, gl2_off_snap, Mapped);
  CHECK(w.walls.crystals[0].off && w.base[s_gl2.p4 + 11u] == 0u);
  CHECK(w.walls.Set(w.base, w.walls.crystals[0], true, Mapped));
  CHECK(!w.walls.crystals[0].off);
  for (uint32_t i = 0; i < 6u; ++i) {
    CHECK(w.base[s_gl2.p4 + i * 12u + 11u] == c0_mat[i]);
    for (uint32_t k = 0; k < 3u; ++k) {
      CHECK(g::ReadBeFloat(w.base, s_gl2.p3 + i * 12u + k * 4u) == c0_verts[i * 3u + k]);
    }
  }

  // 6. Caching a new GL2 source when crystals[0] is empty and crystals[1] is populated clears stale slots [0,2,3,4].
  const guards::WallSource s_gl2_new = init_d2uc_block(dat + 0x2000u, 30u, 0x61u);
  w.walls.ForgetProps();
  bind_source(s_gl2_new);
  snap_prop(w.walls.crystals[1], s_gl2_new, 6u, 6u);
  const std::vector<uint8_t> c1_new_mat = w.walls.crystals[1].orig_mat11;
  const std::vector<float> c1_new_verts = w.walls.crystals[1].orig_verts;
  w.walls.CacheActiveProps();
  CHECK(StageWalls::SameWallSource(w.walls.gl2_cache_source, s_gl2_new));
  CHECK(w.walls.gl2_crystals_cache[0].orig_verts.empty());
  CHECK(w.walls.gl2_crystals_cache[1].orig_mat11 == c1_new_mat);
  CHECK(w.walls.gl2_crystals_cache[1].orig_verts == c1_new_verts);
  CHECK(w.walls.gl2_crystals_cache[2].orig_verts.empty());
  CHECK(w.walls.gl2_crystals_cache[3].orig_verts.empty());
  CHECK(w.walls.gl2_crystals_cache[4].orig_verts.empty());

  // 7. Clearing the prop cache (stage unload / new dat_ptr) drops cached backups.
  w.walls.ClearPropCache();
  w.walls.ForgetProps();
  CHECK(!w.walls.RestoreCachedProps(s_gl1));
  CHECK(!w.walls.RestoreCachedProps(s_gl2));
  CHECK(!w.walls.RestoreCachedProps(s_gl2_new));
}

}  // namespace

int main() {
  NothingChangedNothingWritten();
  NeverInstalled();
  EachChangeIsPutBack();
  LaterValuesOfTheGameStay();
  TheGameWasFaster();
  TheCursorOfTheList();
  SlotIdleWithOurStage();
  SlotIdleWithAnotherStage();
  SlotStillLoading();
  OurStageToAnotherOfOurs();
  GateClosesInAFight();
  WallsOfAStageThatIsGone();
  RimEdgeWithoutActiveClass();
  OnlyALoadedStageIsOurs();
  NoReplayOfOurStage();
  OurLightOnlyForOurStage();
  SyncWallsAcrossTierRollback();
  PropBackupSurvivesTierSwitch();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
