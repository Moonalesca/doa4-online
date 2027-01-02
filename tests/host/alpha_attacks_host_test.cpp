// Host unit tests for doa4_alpha_attacks.h: A152DIM2 wholesale bundle relocation and per-slot switching.
// Optionally pass a path to a real alpha152_dimensions.bin as argv[1] to validate it end-to-end as well.

#include "../../src/doa4_alpha_attacks.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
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

constexpr uint32_t kVanillaBase = 0x12000000;
constexpr uint32_t kBundleAddr = 0x14000000;
constexpr uint32_t kSaveAddr = 0x15000000;
constexpr uint32_t kAnimCellsBase = 0x16000000;
constexpr uint32_t PackOf(uint32_t slot) { return kVanillaBase + slot * 0x40000; }
constexpr uint32_t CellsOf(uint32_t slot) { return kAnimCellsBase + slot * 0x2000; }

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

  void LoadAlpha(uint32_t slot) {
    const uint32_t pack = PackOf(slot);
    Be32(ab::kPackBuffers + slot * ab::kPackBuffersStride, pack);
    for (uint32_t i = 0; i < aa::kHeaderFields; ++i) {
      const uint32_t off = i < ab::kHeader.size() ? ab::kHeader[i] : (i == 22 ? 0u : 0x18000u + 4 * i);
      Be32(pack + 4 * i, off ? pack + off : 0u);
      Be32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * i, off ? pack + off : 0u);
    }
    // Distinct vanilla Xbox 360 attack hit-spark tails (+0x34..+0x3F) on rows 0..200.
    for (uint32_t row = 0; row < aa::kDoa4AttackRowCount; ++row) {
      const uint32_t tail = pack + aa::kDoa4AttackRowsOffset + row * aa::kAttackRowSize + aa::kAttackTailOffset;
      Be32(tail, 0x000002B9u);
      Be32(tail + 4, 0x03E90000u + row);
      Be32(tail + 8, 0x03EC0000u);
    }
    // Animation table for this slot: entries 0..1023 (including 1000+ universal throw-victim slots).
    const uint32_t cells = CellsOf(slot);
    Be32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * aa::kAnimationField, cells);
    for (uint32_t a = 0; a < 1024; ++a) Be32(cells + 4 * a, 0x18000000u + slot * 0x10000u + a * 4u);
  }

  void Fighter(uint32_t side, bool human, uint32_t slot) {
    const uint32_t f = ab::kFighters + side * ab::kFighterStride;
    mem[f + ab::kFighterHumanOffset] = human ? 1 : 0;
    mem[f + ab::kFighterActiveOffset] = 1;
    mem[f + ab::kFighterSlotOffset] = uint8_t(slot);
  }
};

// Build a minimal, structurally valid A152DIM2 bundle for unit testing.
std::vector<uint8_t> MakeSyntheticBundle() {
  std::vector<uint8_t> pack(0x88, 0);
  std::array<uint32_t, aa::kHeaderFields> hdr = {};
  const auto align4 = [&] {
    while (pack.size() % 4 != 0) pack.push_back(0);
  };
  const auto push32 = [&](uint32_t v) {
    pack.push_back(uint8_t(v >> 24));
    pack.push_back(uint8_t(v >> 16));
    pack.push_back(uint8_t(v >> 8));
    pack.push_back(uint8_t(v));
  };

  hdr[0] = uint32_t(pack.size());  // 0x88 moves
  pack.resize(pack.size() + 10 * 16, 0x11);
  align4();

  hdr[2] = uint32_t(pack.size());  // attacks: 203 rows x 64 bytes
  pack.resize(pack.size() + 203 * aa::kAttackRowSize, 0x22);
  align4();

  hdr[3] = uint32_t(pack.size());  // holds
  pack.resize(pack.size() + 11 * 24, 0x33);
  hdr[32] = uint32_t(pack.size());  // grabs
  pack.resize(pack.size() + 18 * 38, 0x44);
  align4();

  // hdr[4]: 1 record + terminator (-1 at +4)
  const uint32_t h4_hit = uint32_t(pack.size());
  pack.push_back(20);
  pack.push_back(0xFF);
  align4();
  hdr[4] = uint32_t(pack.size());
  pack.resize(pack.size() + 32, 0);
  aa::detail::PutBe32(pack, hdr[4] + 4, h4_hit);
  pack.resize(pack.size() + 32, 0);
  aa::detail::PutBe32(pack, hdr[4] + 32 + 4, aa::kNone);

  // hdr[5] & hdr[6]: 1 throw hitlist + 1 throw record + terminator (-1 at +8)
  hdr[5] = uint32_t(pack.size());
  pack.push_back(50);
  pack.push_back(0xFF);
  align4();
  hdr[6] = uint32_t(pack.size());
  pack.resize(pack.size() + 24, 0);
  aa::detail::PutBe32(pack, hdr[6] + 8, hdr[5]);
  pack.resize(pack.size() + 24, 0);
  aa::detail::PutBe32(pack, hdr[6] + 24 + 8, aa::kNone);

  // hdr[7]: terminator only
  hdr[7] = uint32_t(pack.size());
  pack.resize(pack.size() + 24, 0);
  aa::detail::PutBe32(pack, hdr[7] + 8, aa::kNone);

  // hdr[8]
  hdr[8] = uint32_t(pack.size());
  pack.resize(pack.size() + 16, 0x55);

  // hdr[31], hdr[25], hdr[1]: 1 command program, 1 command list
  hdr[31] = uint32_t(pack.size());
  pack.push_back(0xB0);
  pack.push_back(0x00);
  pack.push_back(0x22);
  const uint32_t prog_end = uint32_t(pack.size()) - 1;
  align4();
  hdr[25] = uint32_t(pack.size());
  push32(prog_end);
  push32(0);
  hdr[1] = uint32_t(pack.size());
  push32(hdr[25]);
  push32(hdr[25]);  // shared list offset exercises deduplication
  push32(0);

  hdr[27] = uint32_t(pack.size());
  push32(0);
  hdr[28] = uint32_t(pack.size());
  pack.resize(pack.size() + 120, 0);
  hdr[30] = uint32_t(pack.size());
  pack.resize(pack.size() + 64, 0);
  hdr[20] = uint32_t(pack.size());
  pack.resize(pack.size() + 16 * 16, 0);

  // hdr[21]: 1024 script pointers + 1 script body
  hdr[21] = uint32_t(pack.size());
  pack.resize(pack.size() + aa::kScriptSlots * 4, 0);
  const uint32_t script_body = uint32_t(pack.size());
  pack.push_back(0xFF);
  pack.push_back(0xFF);
  align4();
  aa::detail::PutBe32(pack, hdr[21] + 4 * 301, script_body);

  for (uint32_t i = 0; i < aa::kHeaderFields; ++i) aa::detail::PutBe32(pack, 4 * i, hdr[i]);

  // Bundle header + pack + 2 synthetic animations (301, 637).
  std::vector<uint8_t> out(aa::kBundleHeaderSize, 0);
  for (uint32_t i = 0; i < 8; ++i) out[i] = uint8_t(aa::kBundleMagic[i]);
  aa::detail::PutBe32(out, 8, uint32_t(pack.size()));
  aa::detail::PutBe32(out, 12, 2);
  out.insert(out.end(), pack.begin(), pack.end());

  for (const uint32_t anim_id : {301u, 637u}) {
    const uint32_t table_off = 16;
    const uint32_t block_size = table_off + 4 * aa::kAnimationChannels;
    const uint32_t rec_at = uint32_t(out.size());
    out.resize(rec_at + 12 + block_size, 0);
    aa::detail::PutBe32(out, rec_at, anim_id);
    aa::detail::PutBe32(out, rec_at + 4, block_size);
    aa::detail::PutBe32(out, rec_at + 8, table_off);
    for (uint32_t c = 0; c < aa::kAnimationChannels; ++c) {
      aa::detail::PutBe32(out, rec_at + 12 + table_off + 4 * c, c == 0 ? 4u : aa::kNone);
    }
  }
  return out;
}

void TestRelocateAndSwitch(std::vector<uint8_t> file) {
  aa::Bundle bundle;
  CHECK(aa::Relocate(file, kBundleAddr, &bundle));
  CHECK(bundle.Ready());
  CHECK(bundle.anims[301] != 0 && bundle.anims[637] != 0);

  Fake f;
  for (uint32_t i = 0; i < file.size(); ++i) f.mem[kBundleAddr + i] = file[i];
  f.LoadAlpha(0);
  f.LoadAlpha(1);
  f.Fighter(0, true, 0);
  f.Fighter(1, false, 1);
  f.mem[ab::kGameModeAddr] = 3;  // Story Mode: P1 gets Dimensions, CPU Boss keeps vanilla DOA4!

  const doa4::GuestBytes g = f.Bytes();
  const auto vanilla_slot0_pack_copy = [&] {
    std::vector<uint8_t> v(0x100);
    for (uint32_t i = 0; i < v.size(); ++i) v[i] = g.Read(PackOf(0) + i);
    return v;
  }();
  const uint32_t orig_cell_301 = f.Get32(CellsOf(0) + 4 * 301);
  const uint32_t orig_cell_1005 = f.Get32(CellsOf(0) + 4 * 1005);
  const uint32_t orig_ai_ptr = f.Get32(ab::kPackPointers + 4 * 9);
  const uint32_t orig_x360_ptr = f.Get32(ab::kPackPointers + 4 * 23);

  CHECK(aa::StepSide(g, 0, true, bundle, kSaveAddr) == aa::Result::kToDimensions);
  CHECK(aa::StepSide(g, 1, true, bundle, kSaveAddr) == aa::Result::kNothing);
  CHECK(aa::IsDimensionsActive(g, 0, bundle));
  CHECK(!aa::IsDimensionsActive(g, 1, bundle));

  // Replaced pointers point into wholesale bundle; preserved DOA4 AI/X360 pointers stay untouched.
  CHECK(f.Get32(ab::kPackPointers) == bundle.pack_addr + bundle.hdr[0]);
  CHECK(f.Get32(ab::kPackPointers + 4 * 2) == bundle.pack_addr + bundle.hdr[2]);
  CHECK(f.Get32(ab::kPackPointers + 4 * 32) == bundle.pack_addr + bundle.hdr[32]);
  CHECK(f.Get32(ab::kPackPointers + 4 * 9) == orig_ai_ptr);
  CHECK(f.Get32(ab::kPackPointers + 4 * 23) == orig_x360_ptr);

  // Authentic Xbox 360 attack hit-spark tails (+0x34..+0x3F) inherited from vanilla pack for rows 0..200.
  const uint32_t dim_atk0 = bundle.pack_addr + bundle.hdr[2];
  CHECK(f.Get32(dim_atk0 + aa::kAttackTailOffset) == 0x000002B9u);
  CHECK(f.Get32(dim_atk0 + 200 * aa::kAttackRowSize + aa::kAttackTailOffset + 4) == 0x03E90000u + 200u);

  // Local anims (< 1000) patched; universal throw-victim slots (1000+) untouched; vanilla pack bytes untouched.
  CHECK(f.Get32(CellsOf(0) + 4 * 301) == bundle.anims[301]);
  CHECK(f.Get32(CellsOf(0) + 4 * 1005) == orig_cell_1005);
  for (uint32_t i = 0; i < vanilla_slot0_pack_copy.size(); ++i) {
    CHECK(g.Read(PackOf(0) + i) == vanilla_slot0_pack_copy[i]);
  }

  // Idempotent on second step: zero guest writes.
  f.writes = 0;
  CHECK(aa::StepSide(g, 0, true, bundle, kSaveAddr) == aa::Result::kNothing);
  CHECK(f.writes == 0);

  // CPU Boss in Time Attack (4) also keeps vanilla; CPU in Versus (1) gets Dimensions.
  f.mem[ab::kGameModeAddr] = 4;
  CHECK(aa::StepSide(g, 1, true, bundle, kSaveAddr) == aa::Result::kNothing);
  f.mem[ab::kGameModeAddr] = 1;
  CHECK(aa::StepSide(g, 1, true, bundle, kSaveAddr) == aa::Result::kToDimensions);
  CHECK(aa::IsDimensionsActive(g, 1, bundle));
  // Back to Story Mode (3): CPU switches cleanly back to untouched vanilla DOA4.
  f.mem[ab::kGameModeAddr] = 3;
  CHECK(aa::StepSide(g, 1, true, bundle, kSaveAddr) == aa::Result::kToDoa4);
  CHECK(!aa::IsDimensionsActive(g, 1, bundle));

  // Toggle off: P1 restores exact vanilla pack pointers and exact vanilla animation pointers.
  CHECK(aa::StepSide(g, 0, false, bundle, kSaveAddr) == aa::Result::kToDoa4);
  CHECK(!aa::IsDimensionsActive(g, 0, bundle));
  CHECK(f.Get32(ab::kPackPointers) == PackOf(0) + ab::kHeader[0]);
  CHECK(f.Get32(CellsOf(0) + 4 * 301) == orig_cell_301);
  CHECK(f.Get32(CellsOf(0) + 4 * 1005) == orig_cell_1005);

  // Fresh reload by the game into slot 0 is detected and switched cleanly again.
  f.LoadAlpha(0);
  CHECK(aa::StepSide(g, 0, true, bundle, kSaveAddr) == aa::Result::kToDimensions);
  CHECK(aa::IsDimensionsActive(g, 0, bundle));
}

void TestRejectsBadBundles() {
  aa::Bundle b;
  std::vector<uint8_t> good = MakeSyntheticBundle();
  {
    auto bad = good;
    bad[7] = '1';  // old A152DIM1 magic rejected
    CHECK(!aa::Relocate(bad, kBundleAddr, &b));
  }
  {
    auto bad = good;
    bad.pop_back();  // truncated
    CHECK(!aa::Relocate(bad, kBundleAddr, &b));
  }
  {
    auto bad = good;
    aa::detail::PutBe32(bad, 16 + 4 * 9, 0x100);  // forbidden preserved field non-zero
    CHECK(!aa::Relocate(bad, kBundleAddr, &b));
  }
  CHECK(!aa::Relocate(good, 0, &b));
  CHECK(!aa::Relocate(good, kBundleAddr + 2, &b));
}

}  // namespace

int main(int argc, char** argv) {
  TestRelocateAndSwitch(MakeSyntheticBundle());
  TestRejectsBadBundles();
  if (argc > 1) {
    std::ifstream in(argv[1], std::ios::binary);
    CHECK(in.good());
    std::vector<uint8_t> real_file((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    TestRelocateAndSwitch(real_file);
    std::printf("validated real bundle: %s (%zu bytes)\n", argv[1], real_file.size());
  }
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
