// Host unit tests for doa4_alpha_attacks.h: the tables, giving a pack the attacks and taking them back.
// With a path to DOA4's own alpha.bin (anm.afs entry 17) as the argument the same checks also run on that file.

#include "../../src/doa4_alpha_attacks.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <vector>

namespace {

namespace aa = doa4::alpha_attacks;
namespace ab = doa4::alpha_balance;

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

constexpr uint32_t kBase = 0x12000000, kBuffers = 0x13000000, kGrabField = 0x18000;
constexpr uint32_t kAnimationCells = 0x14000000;
constexpr aa::Animations kBoth = {0x15000100, 0x15002000};
constexpr uint32_t PackOf(uint32_t slot) { return kBase + slot * 0x40000; }

struct Fake {
  std::map<uint32_t, uint8_t> mem;
  int writes = 0;

  doa4::GuestBytes Bytes() {
    return {[this](uint32_t a) {
              const auto it = mem.find(a);
              return it == mem.end() ? uint8_t(0) : it->second;
            },
            [this](uint32_t a, uint8_t v) {
              ++writes;
              mem[a] = v;
            }};
  }
  void Be32(uint32_t a, uint32_t v) {
    for (int i = 0; i < 4; ++i) mem[a + i] = uint8_t(v >> (24 - 8 * i));
  }
  uint32_t Get32(uint32_t a) { return Bytes().ReadBe32(a); }

  // A pack that has only what the two headers look at.
  void LoadAlpha(uint32_t slot) {
    const uint32_t pack = PackOf(slot);
    Be32(ab::kPackBuffers + slot * ab::kPackBuffersStride, pack);
    for (uint32_t i = 0; i < ab::kHeader.size(); ++i) {
      Be32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * i, pack + ab::kHeader[i]);
    }
    Be32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * aa::kGrabRowsField, pack + kGrabField);
    ab::ForEachValue([&](const ab::Value& v) {
      if (v.size == 2) mem[pack + v.offset] = uint8_t(v.doa4 >> 8);
      mem[pack + v.offset + v.size - 1] = uint8_t(v.doa4);
      return true;
    });
    for (const ab::Command& c : ab::kCommands) Be32(pack + c.offset, ab::CommandAddress(pack, c.doa4));
    for (uint32_t i = 0; i < 48; ++i) Be32(pack + aa::kCommandCells + 4 * i, pack + 0x7C00 + 4 * i);
    for (uint32_t i = 0; i < aa::kGrabRowSize * aa::kGrabRowCount; ++i) mem[pack + kGrabField + i] = uint8_t(i);
    for (const aa::GrabFix& x : aa::kGrabFixes) {
      mem[pack + kGrabField + x.row * aa::kGrabRowSize + 2 * x.column] = uint8_t(x.doa4 >> 8);
      mem[pack + kGrabField + x.row * aa::kGrabRowSize + 2 * x.column + 1] = uint8_t(x.doa4);
    }
    for (const aa::Fix& x : aa::kFixes) {
      const std::vector<uint8_t> old = aa::detail::Bytes(x.doa4, false);
      for (uint32_t i = 0; i < old.size(); ++i) mem[pack + x.offset + i] = old[i];
    }
  }
  // DOA4's own file, with the pointers this code touches turned into addresses as sub_823FB900 does.
  bool LoadFile(uint32_t slot, const std::vector<uint8_t>& file) {
    if (file.size() < 0x12110) return false;
    const uint32_t pack = PackOf(slot);
    for (uint32_t i = 0; i < file.size(); ++i) mem[pack + i] = file[i];
    Be32(ab::kPackBuffers + slot * ab::kPackBuffersStride, pack);
    for (uint32_t i = 0; i < 33; ++i) {
      const uint32_t offset = Get32(pack + 4 * i);
      Be32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * i, offset ? pack + offset : 0);
    }
    std::set<uint32_t> done;
    for (uint32_t cell = pack + aa::kCommandCells; Get32(cell) != 0; cell += 4) {
      const uint32_t list = pack + Get32(cell);
      Be32(cell, list);
      if (!done.insert(list).second) continue;
      for (uint32_t e = list; Get32(e) != 0 && Get32(e) < pack; e += 4) Be32(e, pack + Get32(e));
    }
    for (uint32_t i = 0; i < 1024; ++i) {
      Be32(pack + aa::kScriptCells + 4 * i, pack + Get32(pack + aa::kScriptCells + 4 * i));
    }
    return true;
  }
  // The slot's table of animations is its own file, as after loading.
  void Animations(uint32_t slot) {
    Be32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * aa::kAnimationField, kAnimationCells + slot * 0x1000);
    for (uint32_t i = 0; i < 1024; ++i) Be32(kAnimationCells + slot * 0x1000 + 4 * i, 0x16000000 + i);
  }
  void Fighter(uint32_t side, uint32_t slot) {
    const uint32_t f = ab::kFighters + side * ab::kFighterStride;
    mem[f + ab::kFighterHumanOffset] = 1;
    mem[f + ab::kFighterActiveOffset] = 1;
    mem[f + ab::kFighterSlotOffset] = uint8_t(slot);
  }
  uint32_t ListOf(uint32_t slot, uint32_t index) { return Get32(PackOf(slot) + aa::kCommandCells + 4 * index); }
  std::vector<uint32_t> Programs(uint32_t slot, uint32_t index) {
    std::vector<uint32_t> out;
    for (uint32_t a = ListOf(slot, index); Get32(a) != 0; a += 4) out.push_back(Get32(a));
    return out;
  }
};

bool Whole(std::string_view text) { return !aa::detail::Bytes(text, false).empty(); }

void TestTables() {
  // Every byte written once, and none that the balance writes too.
  const std::vector<uint8_t> grabs = [] {
    std::vector<uint8_t> v(aa::kGrabRowSize * aa::kGrabRowCount);
    for (const aa::GrabFix& x : aa::kGrabFixes) {
      v[x.row * aa::kGrabRowSize + 2 * x.column] = uint8_t(x.doa4 >> 8);
      v[x.row * aa::kGrabRowSize + 2 * x.column + 1] = uint8_t(x.doa4);
    }
    return v;
  }();
  const aa::Plan plan = aa::Build(1, PackOf(1), kBuffers, grabs, kAnimationCells, kBoth);
  CHECK(plan.ok);
  std::set<uint32_t> bytes;
  for (const aa::Write& w : plan.writes) {
    for (uint32_t i = 0; i < w.bytes.size(); ++i) CHECK(bytes.insert(w.address + i).second);
  }
  ab::ForEachValue([&](const ab::Value& v) {
    for (uint32_t i = 0; i < v.size; ++i) CHECK(!bytes.contains(PackOf(1) + v.offset + i));
    return true;
  });
  for (const ab::Command& c : ab::kCommands) CHECK(!bytes.contains(PackOf(1) + c.offset));

  CHECK(aa::NewId(751) == aa::NewId(750) + 1);
  for (const aa::Patch& p : aa::kPatches) CHECK(Whole(p.bytes));
  for (const aa::Patch& p : aa::kPatches) {
    const size_t size = p.bytes.size() / 2;
    CHECK(size == 1 || size == 2 || size == 10 || size == 16 || size == 0x40);
  }
  for (const aa::Patch& p : aa::kAnimationPatches) {
    CHECK(Whole(p.bytes));
    const size_t size = aa::detail::Bytes(p.bytes, false).size();
    CHECK(size == 10 || size == 16 || size == 0x40);
  }
  CHECK(aa::detail::Bytes(aa::kDiveAttackRow.bytes, false).size() == 0x40);
  for (const aa::Script& s : aa::kAnimationScripts) CHECK(s.words.size() % 4 == 0 && s.words.ends_with("ffff"));
  for (const aa::Fix& x : aa::kFixes) {
    CHECK(Whole(x.doa4) && Whole(x.dimensions) && x.doa4.size() == x.dimensions.size() && x.doa4 != x.dimensions);
  }
  // No value writes +0x24 of an attack row, the move she goes on with when the strike hits: Dimensions numbers its
  // moves differently.
  const uint32_t rows_end = aa::kAttackRows + 200 * aa::kAttackRowSize;
  const auto link = [&](uint32_t offset, uint32_t size) {
    for (uint32_t a = offset; a < offset + size; ++a) {
      if (a >= aa::kAttackRows && a < rows_end && ((a - aa::kAttackRows) % aa::kAttackRowSize) / 2 == 0x12) return true;
    }
    return false;
  };
  for (const aa::Fix& x : aa::kFixes) CHECK(!link(x.offset, uint32_t(x.doa4.size() / 2)));
  ab::ForEachValue([&](const ab::Value& v) {
    CHECK(!link(v.offset, v.size));
    return true;
  });
  // Every float with a way out has a script that opens (0039) and closes (003a) the time for it.
  for (const aa::Script& s : aa::kFloatScripts) {
    CHECK(Whole(s.words) && s.words.size() % 4 == 0 && s.words.starts_with("001e0000") && s.words.ends_with("ffff"));
    int opens = 0, closes = 0;
    for (size_t i = 0; i < s.words.size(); i += 4) {
      opens += s.words.substr(i, 4) == "0039" ? 1 : 0;
      closes += s.words.substr(i, 4) == "003a" ? 1 : 0;
    }
    CHECK(opens >= 1 && closes == 1);  // 0039 is also a frame number in one
  }
  for (const aa::Script& s : aa::kAttackScripts) CHECK(s.words.size() % 4 == 0 && s.words.ends_with("ffff"));
  CHECK(aa::kVictimTiming.bytes.size() == 32);
  for (const aa::Script& s : aa::kScripts) CHECK(s.words.size() % 4 == 0 && s.words.ends_with("ffff"));
  // Row 0's old value is checked.
  std::vector<uint8_t> other = grabs;
  other[1] = 0xAB;
  CHECK(!aa::Build(1, PackOf(1), kBuffers, other, kAnimationCells, kBoth).ok);
  std::printf("buffer: %u + saved bytes of %zu writes, of %u\n", plan.saved, plan.writes.size(), aa::kSlotBufferSize);
}

void CheckAttacks(Fake& f, uint32_t slot, bool dive) {
  const uint32_t pack = PackOf(slot), buffer = kBuffers + slot * aa::kSlotBufferSize;
  const doa4::GuestBytes g = f.Bytes();
  CHECK(f.Programs(slot, 31).empty());
  CHECK(f.Programs(slot, 12).empty());
  CHECK(f.Programs(slot, 14).size() == 1);
  CHECK(f.Programs(slot, 25).size() == 4);
  CHECK(f.Programs(slot, 18).size() == (dive ? 4u + 108 : 4u + 52));
  CHECK(f.Programs(slot, 30).size() == 97);
  // Plain P+K gives move 328; the last entry points at the program's last byte.
  const uint32_t pk = f.Programs(slot, 25).back();
  CHECK(g.Read(pk) == 0x06 && g.Read(pk - 5) == 0x48 && g.Read(pk - 4) == 0x01 && g.Read(pk - 3) == 0x22);
  // 6KKKK: no program of the kick list gives 535 after 536 any more.
  for (const uint32_t p : f.Programs(slot, 30)) CHECK(p != pack + 0x6CEE);
  // The first way out of the float: move 418, facing, P or F.
  const uint32_t first = f.Programs(slot, 18)[4];
  const uint16_t result = aa::NewId(dive ? 632 : 636);
  CHECK(g.Read(first) == 0x23 && g.Read(first - 1) == 0x02 && g.Read(first - 3) == (dive ? 0x02 : 0x01));
  CHECK(g.Read(first - 7) == 0x01 && g.Read(first - 8) == 0xA2);
  CHECK(g.Read(first - 11) == uint8_t(result) && g.Read(first - 10) == result >> 8);
  if (dive) {
    const uint32_t cells = kAnimationCells + slot * 0x1000;
    CHECK(f.Get32(cells + 4 * 301) == kBoth.dive && f.Get32(cells + 4 * 637) == kBoth.strike);
    CHECK(g.Read(pack + aa::MoveAt(aa::NewId(632)) + 5) == aa::kDiveRow);
    CHECK(g.Read(pack + aa::MoveAt(442)) == 0x02 && g.Read(pack + aa::MoveAt(442) + 1) == 0x7D);
  }
  // The added grab row leads to the new throw, and the rows before it are the pack's.
  const uint32_t rows = f.Get32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * aa::kGrabRowsField);
  CHECK(rows >= buffer && rows < buffer + aa::kSlotBufferSize);
  const uint32_t added = rows + aa::kGrabRow * aa::kGrabRowSize;
  CHECK(g.Read(added + 8) * 256 + g.Read(added + 9) == aa::NewId(750));
  CHECK(g.Read(rows) * 256 + g.Read(rows + 1) == 666);
  CHECK(g.Read(pack + aa::MoveAt(aa::NewId(653)) + 5) == aa::kGrabRow);
  CHECK(g.Read(pack + aa::MoveAt(aa::NewId(595)) + 5) == aa::kChainRow);
  for (const uint32_t row : {173u, 174u, aa::kChainRow, aa::kChainEndRow}) {
    CHECK(g.Read(pack + aa::RowAt(row) + 0x2B) == 12);
  }
  const uint32_t hits = f.Get32(pack + aa::kThrowRecords + aa::kThrowRow * aa::kThrowRecordSize + 8);
  CHECK(g.Read(hits) == 50 && g.Read(hits + 1) == 0xFF);
  for (const aa::Script& s : aa::kFloatScripts) {
    const uint32_t script = f.Get32(pack + aa::kScriptCells + 4 * s.animation);
    CHECK(script >= buffer && script < buffer + aa::kSlotBufferSize && script % 4 == 0);
    CHECK(g.Read(script) == 0 && g.Read(script + 1) == 0x1E);
  }
  for (const aa::Script& s : aa::kScripts) {
    const uint32_t script = f.Get32(pack + aa::kScriptCells + 4 * s.animation);
    CHECK(g.Read(script) == 0 && g.Read(script + 1) == 0 && g.Read(script + 2) == 0x02 && g.Read(script + 3) == 0x59);
  }
}

void TestOnOff(Fake& f, uint32_t slot, const aa::Animations& animations) {
  f.Animations(slot);
  f.Fighter(0, slot);
  const doa4::GuestBytes g = f.Bytes();
  const auto before = f.mem;
  const uint32_t buffer = kBuffers + slot * aa::kSlotBufferSize;
  CHECK(aa::StepSlot(g, slot, kBuffers, animations) == aa::Result::kNothing);  // DOA4's balance: DOA4's attacks
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kToDimensions);
  CHECK(aa::StepSlot(g, slot, 0) == aa::Result::kNothing);
  CHECK(aa::StepSlot(g, slot, kBuffers, animations) == aa::Result::kAdded);
  CHECK(ab::Classify(g, slot) == ab::Pack::kDimensions);  // the balance still knows the pack
  CheckAttacks(f, slot, animations.Ready());
  f.writes = 0;
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kNothing);
  CHECK(aa::StepSlot(g, slot, kBuffers, animations) == aa::Result::kNothing);
  CHECK(f.writes == 0);
  CHECK(ab::StepSide(g, 0, false) == ab::Result::kToDoa4);
  CHECK(aa::StepSlot(g, slot, kBuffers, animations) == aa::Result::kRemoved);
  for (const auto& [address, value] : before) CHECK(g.Read(address) == value);
  for (const auto& [address, value] : f.mem) {
    if (!before.contains(address)) {
      CHECK((address >= buffer && address < buffer + aa::kSlotBufferSize) || value == 0);
    }
  }
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kToDimensions);
  CHECK(aa::StepSlot(g, slot, kBuffers, animations) == aa::Result::kAdded);
}

void TestReloadAndMirror() {
  Fake f;
  f.LoadAlpha(0);
  f.LoadAlpha(1);
  TestOnOff(f, 0, {});
  {
    Fake with;
    with.LoadAlpha(3);
    TestOnOff(with, 3, kBoth);
  }
  const doa4::GuestBytes g = f.Bytes();
  CHECK(f.ListOf(1, 18) < kBuffers);  // the other one is as it was
  f.LoadAlpha(0);                     // the game loads the pack again
  CHECK(aa::StepSlot(g, 0, kBuffers) == aa::Result::kNothing);
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kToDimensions);
  CHECK(aa::StepSlot(g, 0, kBuffers) == aa::Result::kAdded);
  CheckAttacks(f, 0, false);
}

void TestUnexpected() {
  Fake f;
  f.LoadAlpha(2);
  f.Fighter(0, 2);
  f.mem[PackOf(2) + kGrabField + 1] = 0x55;
  const doa4::GuestBytes g = f.Bytes();
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kToDimensions);
  f.writes = 0;
  CHECK(aa::StepSlot(g, 2, kBuffers) == aa::Result::kFailed);
  CHECK(aa::StepSlot(g, 1, kBuffers) == aa::Result::kNothing);  // no pack there
  CHECK(f.writes == 0);
  // The same with one old value that is not DOA4's.
  f.LoadAlpha(2);
  f.mem[PackOf(2) + aa::kFixes[0].offset] = 0x77;
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kToDimensions);
  f.writes = 0;
  CHECK(aa::StepSlot(g, 2, kBuffers) == aa::Result::kFailed);
  CHECK(f.writes == 0);
}

// The animation file: channel offsets become addresses, and anything else is refused.
void TestAnimationFile() {
  const auto make = [](uint32_t second) {
    std::vector<uint8_t> file(aa::kFileMagic.begin(), aa::kFileMagic.end());
    const auto be32 = [&](uint32_t v) { aa::detail::AppendBe32(file, v); };
    for (const uint32_t id : {301u, second}) {
      be32(id);
      be32(8 + 4 * aa::kChannels);
      be32(8);
      be32(0x11111111);
      be32(0x22222222);
      for (uint32_t c = 0; c < aa::kChannels; ++c) be32(c == 0 ? 0 : c == 1 ? aa::kNoChannel : 4);
    }
    return file;
  };
  std::vector<uint8_t> file = make(637);
  aa::Animations a;
  CHECK(aa::Relocate(file, 0x15000000, &a));
  CHECK(a.dive == 0x15000000 + 8 + 12 + 8 && a.strike == a.dive + 4 * aa::kChannels + 12 + 8);
  const auto word = [&](uint32_t address) {
    const uint32_t i = address - 0x15000000;
    return (uint32_t(file[i]) << 24) | (uint32_t(file[i + 1]) << 16) | (uint32_t(file[i + 2]) << 8) | file[i + 3];
  };
  CHECK(word(a.dive) == 0x15000000 + 20 && word(a.dive + 4) == 0 && word(a.dive + 8) == 0x15000000 + 24);
  CHECK(word(a.strike) == a.strike - 8);
  aa::Animations none;
  for (size_t size = 0; size < make(637).size(); ++size) {
    std::vector<uint8_t> cut = make(637);
    cut.resize(size);
    CHECK(!aa::Relocate(cut, 0x15000000, &none));
  }
  file = make(638);
  CHECK(!aa::Relocate(file, 0x15000000, &none));
  file = make(637);
  file[8 + 12 + 8 + 4 * 5 + 1] = 0x7F;  // a channel outside the block
  CHECK(!aa::Relocate(file, 0x15000000, &none));
  file = make(637);
  file.push_back(0);
  CHECK(!aa::Relocate(file, 0x15000000, &none));
  CHECK(!none.Ready());
}

// The file itself: what the lists keep is there, and what the new moves take is free.
void TestFile(const std::vector<uint8_t>& file) {
  Fake f;
  if (!f.LoadFile(0, file)) {
    CHECK(!"the file is too short");
    return;
  }
  const uint32_t pack = PackOf(0);
  std::set<uint32_t> known;
  std::set<uint32_t> started;
  for (uint32_t i = 0; f.ListOf(0, i) != 0; ++i) {
    for (const uint32_t p : f.Programs(0, i)) known.insert(p);
  }
  const uint32_t moves = (ab::kHeader[2] - ab::kHeader[0]) / ab::kMoveSize;
  std::set<uint32_t> strike_rows, throw_rows;
  for (uint32_t id = 0; id < moves; ++id) {
    const uint32_t e = pack + aa::MoveAt(id);
    started.insert(f.mem[e + 2] * 256u + f.mem[e + 3]);  // the next move
    const uint8_t type = f.mem[e + 4];
    if (type == 3 || type == 2 || type == 14) strike_rows.insert(f.mem[e + 5]);
    if (type == 10 || type == 4) throw_rows.insert(f.mem[e + 5]);
  }
  for (const aa::NewMove& m : aa::kNewMoves) CHECK(!started.contains(m.doa4));
  CHECK(!strike_rows.contains(aa::kChainRow) && !strike_rows.contains(aa::kChainEndRow) &&
        !strike_rows.contains(aa::kDiveRow));
  CHECK(!throw_rows.contains(aa::kThrowRow));
  // Moves 609 and 611 are throw attempts on the same rows as before.
  CHECK(f.mem[pack + aa::MoveAt(609) + 4] == 0x10 && f.mem[pack + aa::MoveAt(611) + 4] == 0x10);
  TestOnOff(f, 0, kBoth);
  uint32_t kept = 0, added = 0;
  for (uint32_t i = 0; f.ListOf(0, i) != 0; ++i) {
    for (const uint32_t p : f.Programs(0, i)) {
      const bool ours = p >= kBuffers && p < kBuffers + aa::kSlotBufferSize;
      CHECK(ours || known.contains(p));
      ++(ours ? added : kept);
    }
  }
  std::printf("file: %u programs kept, %u added\n", kept, added);
}

}  // namespace

int main(int argc, char** argv) {
  TestTables();
  TestReloadAndMirror();
  TestUnexpected();
  TestAnimationFile();
  if (argc > 1) {
    std::ifstream in(argv[1], std::ios::binary);
    const std::vector<uint8_t> file{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    TestFile(file);
  }
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
