// Host unit tests for doa4_phase4_test.h: reading the file, swapping the packs, and the links.

#include "../../src/doa4_phase4_test.h"

#include <cstdint>
#include <cstdio>
#include <unordered_map>
#include <vector>

namespace {

namespace p4 = doa4::phase4_test;

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                                        \
  do {                                                                     \
    ++g_checks;                                                            \
    if (!(cond)) {                                                         \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                                        \
    }                                                                      \
  } while (0)

using Bytes = std::vector<uint8_t>;

void Put16(Bytes& b, size_t o, uint32_t v) { b[o] = uint8_t(v >> 8), b[o + 1] = uint8_t(v); }
void Put32(Bytes& b, size_t o, uint32_t v) { Put16(b, o, v >> 16), Put16(b, o + 2, v); }

constexpr uint32_t kGameSize = 0x4800, kPack = 0xC0, kPackSize = 0x5000;
constexpr uint32_t kAnimRows = kPack + kPackSize, kAnimBody = kAnimRows + 32, kAnimSize = 44 * 4 + 16;
constexpr uint32_t kJumpRows = kAnimBody + 2 * kAnimSize, kLinkRows = kJumpRows + 48, kFileSize = kLinkRows + 3 * 12;
constexpr uint32_t kNewMove = 100;
constexpr uint32_t kBlock = 0x30000000, kTable = 0x20000000;

uint32_t GameField(uint32_t i) { return i == 0 ? 0x88 : 0x88 + i * 0x200; }
uint32_t NewField(uint32_t i) { return i == 0 ? 0x88 : 0x88 + i * 0x240; }

void Seal(Bytes& b) {
  Put32(b, 4, uint32_t(b.size()));
  Put32(b, 8, p4::Crc32(std::span<const uint8_t>(b).subspan(0x10)));
}

// Moves 100-102 are new. Links: 50 -> 100 on a hit with a jump, from frame 12 to 40; 100 -> 101; 101 -> 102 on a hit.
Bytes GoodFile() {
  Bytes b(kFileSize);
  b[0] = 'P', b[1] = '4', b[2] = 'T', b[3] = '1';
  Put32(b, 0x0C, 1);
  for (uint32_t i = 0; i < p4::kFields; ++i) {
    Put32(b, 0x10 + 4 * i, GameField(i));
    Put32(b, kPack + 4 * i, NewField(i));
  }
  Put32(b, 0x94, kGameSize);
  Put32(b, 0x9C, kPack), Put32(b, 0xA0, kPackSize);
  Put32(b, 0xA4, 2), Put32(b, 0xA8, kAnimRows);
  for (uint32_t a = 0; a < 2; ++a) {
    Put16(b, kAnimRows + 12 * a, 700 + a);
    Put32(b, kAnimRows + 12 * a + 4, kAnimBody + a * kAnimSize);
    Put32(b, kAnimRows + 12 * a + 8, kAnimSize);
    for (uint32_t c = 0; c < 44; ++c) Put32(b, kAnimBody + a * kAnimSize + 4 * c, 44 * 4 + (c % 4) * 4);
  }
  Put32(b, 0xAC, 1), Put32(b, 0xB0, kJumpRows);
  Put16(b, kJumpRows + 2, 100);
  Put32(b, 0xB4, 3), Put32(b, 0xB8, kLinkRows);
  const uint32_t links[3][6] = {{50, 100, 12, 40, 0, 1}, {100, 101, 6, 0xFFFF, 0xFFFF, 0}, {101, 102, 10, 0xFFFF, 0xFFFF, 1}};
  for (uint32_t l = 0; l < 3; ++l) {
    for (uint32_t w = 0; w < 5; ++w) Put16(b, kLinkRows + 12 * l + 2 * w, links[l][w]);
    b[kLinkRows + 12 * l + 10] = uint8_t(links[l][5]);
  }
  Put32(b, 0xBC, kNewMove);
  Seal(b);
  return b;
}

struct Game {
  std::unordered_map<uint32_t, uint8_t> mem;
  p4::Test test;
  int rebased = 0, starts = 0, jumps = 0;
  uint32_t last_move = 0, last_row = 0, last_flag = 0;
  bool refuse_jump = false;

  doa4::GuestBytes Bytes() {
    return {[this](uint32_t a) {
              const auto it = mem.find(a);
              return it == mem.end() ? uint8_t(0) : it->second;
            },
            [this](uint32_t a, uint8_t v) { mem[a] = v; }};
  }
  void Set16(uint32_t a, uint32_t v) { mem[a] = uint8_t(v >> 8), mem[a + 1] = uint8_t(v); }
  void Set32(uint32_t a, uint32_t v) { Set16(a, v >> 16), Set16(a + 2, v); }
  uint32_t Get32(uint32_t a) { return Bytes().ReadBe32(a); }
  uint32_t Get16(uint32_t a) { return Get32(a) >> 16; }
  p4::Calls Calls() {
    const auto go = [this](uint32_t side, uint32_t move) {
      Set16(Fighter(side) + p4::kMoveOffset, move);
      Set16(Fighter(side) + p4::kNextMoveOffset, 0xFFFF);
      last_move = move;
    };
    return {[this](uint32_t) { ++rebased; },
            [this, go](uint32_t side, uint32_t move, uint32_t flag) { ++starts, last_flag = flag, go(side, move); },
            [this, go](uint32_t side, uint32_t move, uint32_t row) {
              ++jumps, last_row = row;
              if (!refuse_jump) go(side, move);
            }};
  }
  static uint32_t Fighter(uint32_t side) { return p4::kFighters + side * p4::kFighterStride; }
  static uint32_t Loaded(uint32_t slot) { return 0x12000000 + slot * 0x40000; }
  static uint32_t Pointer(uint32_t slot, uint32_t i) { return p4::kPackPointers + slot * 132 + 4 * i; }

  void Load(uint32_t slot, bool kasumi = true) {  // what sub_823FE150 leaves behind
    Set32(p4::kPackBuffers + slot * p4::kPackBuffersStride, Loaded(slot));
    for (uint32_t i = 0; i < p4::kFields; ++i) Set32(Pointer(slot, i), Loaded(slot) + GameField(i) + (kasumi ? 0 : 4));
    Set32(Pointer(slot, p4::kAnimField), kTable + slot * 0x1000);
    for (uint32_t i = 0; i < 1024; ++i) Set32(kTable + slot * 0x1000 + 4 * i, i < 600 ? 0x21000000 + i : 0);
  }
  void Stand(uint32_t side, uint32_t slot) {
    mem[Fighter(side) + p4::kActiveOffset] = 1;
    mem[Fighter(side) + p4::kSlotOffset] = uint8_t(slot);
    mem[Fighter(side) + p4::kStateOffset] = 0;
    Set16(Fighter(side) + p4::kNextMoveOffset, 0xFFFF);
  }
  void InMove(uint32_t side, uint32_t move, uint32_t next, uint32_t elapsed, uint8_t phase, bool hit) {
    Set16(Fighter(side) + p4::kMoveOffset, move);
    Set16(Fighter(side) + p4::kNextMoveOffset, next);
    mem[Fighter(side) + p4::kStateOffset] = 3;
    mem[Fighter(side) + p4::kPhaseOffset] = phase;
    Set16(p4::kSideBlocks + side * p4::kSideBlockStride + p4::kElapsedOffset, elapsed);
    mem[p4::kSideBlocks + side * p4::kSideBlockStride + p4::kStrikeHitOffset] = hit;
  }
  uint32_t Next(uint32_t side) { return Get16(Fighter(side) + p4::kNextMoveOffset); }
  p4::Result Side(uint32_t side, bool on, bool now = false) { return test.StepSide(Bytes(), Calls(), side, on, now); }
  bool Step(uint32_t side) { return test.Step(Bytes(), Calls(), side); }
};

Game Fight() {
  Game g;
  p4::File f;
  CHECK(p4::Parse(GoodFile(), f).empty());
  g.test.Install(g.Bytes(), kBlock, std::move(f));
  g.Load(0), g.Load(1);
  g.Stand(0, 0), g.Stand(1, 1);
  return g;
}

void TestParse() {
  p4::File f;
  CHECK(p4::Crc32(std::span<const uint8_t>(reinterpret_cast<const uint8_t*>("123456789"), 9)) == 0xCBF43926u);
  CHECK(p4::Parse(GoodFile(), f).empty());
  CHECK(f.anims.size() == 2 && f.links.size() == 3 && f.first_new_move == kNewMove);
  CHECK(f.links[0].jump == 0 && f.links[0].needs_hit && f.links[1].jump == -1 && !f.links[1].needs_hit);
  CHECK(!p4::Parse({}, f).empty());
  {  // every length short of the whole file is refused
    const Bytes good = GoodFile();
    for (size_t n = 0; n < good.size(); n += 7) CHECK(!p4::Parse(Bytes(good.begin(), good.begin() + n), f).empty());
  }
  {
    Bytes b = GoodFile();
    b[kPack + 0x900] ^= 1;
    CHECK(p4::Parse(b, f) == "damaged");
  }
  const auto refused = [&f](size_t offset, uint32_t value, bool half = false) {
    Bytes b = GoodFile();
    half ? Put16(b, offset, value) : Put32(b, offset, value);
    Seal(b);
    CHECK(!p4::Parse(b, f).empty());
  };
  refused(0x00, 0x50345432);             // another magic
  refused(0x0C, 2);                      // another version
  refused(0x9C, kFileSize);              // the pack outside the file
  refused(0xA0, 0xFFFFFFF0);             // and with a size that wraps
  refused(kPack + 4 * 7, kPackSize);     // a field outside the pack
  refused(kPack + 4 * 2, 0x88);          // no move table
  refused(0xBC, 500);                    // no new moves
  refused(0xA4, 0x40000000);             // counts that wrap
  refused(0xAC, 0x40000000);
  refused(0xB4, 0x40000000);
  refused(0xB4, 0);                      // no link
  refused(kAnimBody + 4 * 43, kAnimSize);  // a channel outside its animation
  refused(kAnimRows + 12, 700, true);    // the same number twice
  refused(kAnimRows, 1024, true);        // a number outside the table
  refused(kLinkRows + 2, 5000, true);    // a move that is not there
  refused(kLinkRows + 8, 1, true);       // a jump row that is not there
  refused(kJumpRows + 2, 101, true);     // the row of another move
  refused(kJumpRows + 6, 0x0100, true);  // a row the game would only use at a move's end
}

void TestPacks() {
  Game g = Fight();
  CHECK(g.test.Classify(g.Bytes(), 0) == p4::Pack::kGame);
  CHECK(g.Side(0, false) == p4::Result::kNothing && g.rebased == 0);
  CHECK(g.Side(0, true) == p4::Result::kToTest);
  CHECK(g.test.Classify(g.Bytes(), 0) == p4::Pack::kTest && g.test.Classify(g.Bytes(), 1) == p4::Pack::kGame);
  CHECK(g.Get32(Game::Pointer(0, p4::kAnimField)) == kTable);  // still the game's table
  const uint32_t anim = g.Get32(kTable + 4 * 700);
  CHECK(anim >= kBlock && g.Get32(anim) == anim + 44 * 4);  // offsets became addresses
  CHECK(g.Get32(kTable + 4 * 5) == 0x21000005);
  CHECK(g.Side(0, true) == p4::Result::kNothing && g.rebased == 1);
  CHECK(g.Side(1, true) == p4::Result::kToTest && g.rebased == 2);  // two Kasumis: each her own copy
  CHECK(g.Get32(Game::Pointer(0, 0)) != g.Get32(Game::Pointer(1, 0)));

  g.InMove(0, 100, 0xFFFF, 3, 0, false);  // off: not in the middle of a move, unless a session starts
  CHECK(g.Side(0, false) == p4::Result::kNothing && g.test.Classify(g.Bytes(), 0) == p4::Pack::kTest);
  CHECK(g.Side(0, false, true) == p4::Result::kToGame);
  for (uint32_t i = 0; i < p4::kFields; ++i) {
    if (i != p4::kAnimField) CHECK(g.Get32(Game::Pointer(0, i)) == Game::Loaded(0) + GameField(i));
  }
  g.Stand(0, 0);
  CHECK(g.Side(1, false) == p4::Result::kToGame);

  CHECK(g.Side(0, true) == p4::Result::kToTest && g.rebased == 2);  // back on: not rebased twice
  g.Load(0);                                                        // loaded again: DOA4's until the next step
  CHECK(g.test.Classify(g.Bytes(), 0) == p4::Pack::kGame && g.Side(0, true) == p4::Result::kToTest);
  g.Load(0, false);  // another fighter in the slot
  CHECK(g.Side(0, true) == p4::Result::kNothing && g.Get32(kTable + 4 * 700) == 0);
  g.mem[Game::Fighter(1) + p4::kActiveOffset] = 0;
  CHECK(g.Side(1, true) == p4::Result::kNothing);

  Game used = Fight();  // an animation number that is taken: nothing is changed
  used.Set32(kTable + 4 * 701, 0x21234567);
  CHECK(used.Side(0, true) == p4::Result::kAnimationInUse && used.rebased == 0);
  CHECK(used.Get32(kTable + 4 * 700) == 0 && used.test.Classify(used.Bytes(), 0) == p4::Pack::kGame);
  CHECK(!p4::Test().ready());
}

void TestLinks() {
  Game g = Fight();
  g.InMove(0, 50, 100, 20, 0, true);
  CHECK(!g.Step(0) && g.Next(0) == 100);  // DOA4's pack: the links are not asked
  g.Side(0, true);

  g.InMove(0, 50, 100, 11, 0, false);
  CHECK(!g.Step(0) && g.Next(0) == 100);  // too early, no hit yet: the player's request waits
  g.InMove(0, 50, 100, 11, 0, true);
  CHECK(!g.Step(0) && g.Next(0) == 100);
  g.InMove(0, 50, 100, 12, 0, true);
  CHECK(g.Step(0) && g.jumps == 1 && g.last_move == 100 && g.Get16(g.last_row + 2) == 100);

  g.InMove(0, 50, 100, 30, 2, false);  // guarded or missed: dropped when the move ends
  CHECK(!g.Step(0) && g.Next(0) == 0xFFFF);
  g.InMove(0, 50, 100, 41, 0, true);  // too late
  CHECK(!g.Step(0) && g.Next(0) == 0xFFFF);
  g.InMove(0, 50, 100, 20, 0, true);  // no room behind her
  g.refuse_jump = true;
  CHECK(!g.Step(0) && g.Next(0) == 0xFFFF && g.jumps == 2);

  g.InMove(0, 100, 101, 5, 0, false);
  CHECK(!g.Step(0));
  g.InMove(0, 100, 101, 6, 0, false);
  CHECK(g.Step(0) && g.starts == 1 && g.last_flag == 0);
  g.InMove(0, 100, 101, 2, 2, false);  // the move ends before the link's frame
  CHECK(g.Step(0) && g.last_flag == 3);

  g.InMove(0, 50, 101, 20, 0, true);  // not a link: the game's own strings are left alone
  CHECK(!g.Step(0) && g.Next(0) == 101);
  g.InMove(0, 50, 100, 20, 0, true);
  g.mem[Game::Fighter(0) + p4::kBorrowedOffset] = 1;
  CHECK(!g.Step(0) && g.Next(0) == 100);
  CHECK(!g.Step(2));
}

}  // namespace

int main() {
  TestParse();
  TestPacks();
  TestLinks();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
