// Host unit tests for doa4_jannlee_taunt.cpp.

#include "../../src/doa4_jannlee_taunt.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                                                      \
  do {                                                                                   \
    ++g_checks;                                                                          \
    if (!(cond)) {                                                                       \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);               \
      ++g_failures;                                                                      \
    }                                                                                    \
  } while (0)

struct FakeGuest {
  std::unordered_map<uint32_t, uint8_t> mem;
  bool rdata_writable = false;
  int protect_calls = 0;

  doa4::GuestBytes Bytes() {
    doa4::GuestBytes g;
    g.read = [this](uint32_t addr) -> uint8_t {
      auto it = mem.find(addr);
      return it == mem.end() ? 0 : it->second;
    };
    g.write = [this](uint32_t addr, uint8_t val) {
      if (addr >= 0x82000000 && addr < 0x822F0000 && !rdata_writable) {
        std::fprintf(stderr, "FAIL: write to read-only guest {0x%08x}\n", addr);
        ++g_failures;
        return;
      }
      mem[addr] = val;
    };
    return g;
  }

  doa4::jannlee_taunt::ProtectFn Protect() {
    return [this](uint32_t /*addr*/, uint32_t /*size*/, bool writable) {
      rdata_writable = writable;
      ++protect_calls;
      return true;
    };
  }

  void SeedBe32(uint32_t addr, uint32_t v) {
    mem[addr + 0] = uint8_t((v >> 24) & 0xFF);
    mem[addr + 1] = uint8_t((v >> 16) & 0xFF);
    mem[addr + 2] = uint8_t((v >> 8) & 0xFF);
    mem[addr + 3] = uint8_t(v & 0xFF);
  }

  void SeedBe16(uint32_t addr, uint16_t v) {
    mem[addr + 0] = uint8_t((v >> 8) & 0xFF);
    mem[addr + 1] = uint8_t(v & 0xFF);
  }

  uint32_t ReadBe32(uint32_t addr) const {
    auto r = [&](uint32_t a) {
      auto it = mem.find(a);
      return it == mem.end() ? uint8_t(0) : it->second;
    };
    return (uint32_t(r(addr)) << 24) | (uint32_t(r(addr + 1)) << 16) |
           (uint32_t(r(addr + 2)) << 8) | uint32_t(r(addr + 3));
  }

  uint16_t ReadBe16(uint32_t addr) const {
    auto r = [&](uint32_t a) {
      auto it = mem.find(a);
      return it == mem.end() ? uint8_t(0) : it->second;
    };
    return uint16_t((uint16_t(r(addr)) << 8) | r(addr + 1));
  }
};

void SeedOrigCommandList(FakeGuest& fg) {
  using namespace doa4::jannlee_taunt;
  fg.SeedBe32(kCmdListSpecPtrAddr, kOrigSpecTableAddr);
  fg.mem[kCmdListSpecCountAddr] = kOrigSpecRowCount;

  // Tag each of the 11 original rows uniquely at +0x00 and +0x0C so we can
  // verify exact preservation and ordering.
  for (uint32_t row = 0; row < kOrigSpecRowCount; ++row) {
    const uint32_t base = kOrigSpecTableAddr + row * kCmdListRowBytes;
    fg.SeedBe32(base + 0x00, 0xA0000000u + row);
    fg.SeedBe32(base + 0x0C, 0xB0000000u + row);
  }
}

void SeedRawJannLeePack(FakeGuest& fg, uint32_t pack_addr) {
  using namespace doa4::jannlee_taunt;
  fg.SeedBe32(pack_addr + 0 * 4, kJanleeMoveTableOff);
  fg.SeedBe32(pack_addr + 1 * 4, kJanleeCmdTableOff);
  fg.SeedBe32(pack_addr + 2 * 4, kJanleeAttackTableOff);
  fg.SeedBe32(pack_addr + 9 * 4, kJanleeAiTableOff);

  const uint32_t rec = pack_addr + kJanleeMoveTableOff + uint32_t(kTaunt3MoveId) * 10;
  fg.SeedBe16(rec + 0, kTaunt3AnimId);
  fg.SeedBe16(rec + 2, 0x3FFF);
  fg.mem[rec + 4] = kTaunt3MoveType;
  fg.mem[rec + 5] = 1;
}

void RebaseFakeJannLeePack(FakeGuest& fg, uint32_t pack_addr) {
  using namespace doa4::jannlee_taunt;
  // Simulate the part of sub_823FB900 that rebases sec[1], list[26], list[27].
  const uint32_t cmd_table = pack_addr + kJanleeCmdTableOff;
  fg.SeedBe32(pack_addr + 0 * 4, pack_addr + kJanleeMoveTableOff);
  fg.SeedBe32(pack_addr + 1 * 4, cmd_table);
  fg.SeedBe32(pack_addr + 2 * 4, pack_addr + kJanleeAttackTableOff);
  fg.SeedBe32(pack_addr + 9 * 4, pack_addr + kJanleeAiTableOff);

  const uint32_t l26 = pack_addr + 0x5A58;
  const uint32_t l27 = pack_addr + 0x5A68;
  fg.SeedBe32(cmd_table + kCmdListIndexFPK * 4, l26);
  fg.SeedBe32(cmd_table + kCmdListIndexTauntBtn * 4, l27);

  // Retail janlee.bin list[26] = [0x4971, 0x4953, 0x4963, 0] (rebased)
  const uint32_t orig26[] = {0x4971, 0x4953, 0x4963, 0};
  for (uint32_t i = 0; i < 4; ++i) {
    fg.SeedBe32(l26 + i * 4, orig26[i] ? pack_addr + orig26[i] : 0);
  }
  // Retail janlee.bin list[27] = [0x49c3, 0x49ce, 0x498b, 0x4996, 0x49a7, 0x49b2, 0x4979, 0]
  const uint32_t orig27[] = {0x49c3, 0x49ce, 0x498b, 0x4996, 0x49a7, 0x49b2, 0x4979, 0};
  for (uint32_t i = 0; i < 8; ++i) {
    fg.SeedBe32(l27 + i * 4, orig27[i] ? pack_addr + orig27[i] : 0);
  }
}

void TestCommandListPatch() {
  using namespace doa4::jannlee_taunt;
  FakeGuest fg;
  SeedOrigCommandList(fg);

  Patcher patcher;
  constexpr uint32_t kBuf = 0x10200000;
  const std::string err = patcher.InstallCommandList(fg.Bytes(), kBuf, fg.Protect());
  CHECK(err.empty());
  CHECK(patcher.ready());
  CHECK(fg.protect_calls == 2);
  CHECK(!fg.rdata_writable);  // restored to read-only

  // Header pointer & count updated.
  CHECK(fg.ReadBe32(kCmdListSpecPtrAddr) == kBuf + kBufSpecTableOff);
  CHECK(fg.mem[kCmdListSpecCountAddr] == kNewSpecRowCount);

  // Original rows 0..8 preserved verbatim at 0..8.
  for (uint32_t row = 0; row < 9; ++row) {
    const uint32_t base = kBuf + kBufSpecTableOff + row * kCmdListRowBytes;
    CHECK(fg.ReadBe32(base + 0x00) == 0xA0000000u + row);
    CHECK(fg.ReadBe32(base + 0x0C) == 0xB0000000u + row);
  }

  // Row 9: Taunt 3 (88F+P+K), demo script 0x0131, Command Training match.
  const uint32_t row9 = kBuf + kBufSpecTableOff + 9 * kCmdListRowBytes;
  CHECK(fg.ReadBe32(row9 + 0x00) == kStrTaunt3En);
  CHECK(fg.ReadBe32(row9 + 0x04) == kBuf + kBufJpNameOff);
  CHECK(fg.ReadBe32(row9 + 0x0C) == kStr88FPK);
  CHECK(fg.ReadBe32(row9 + 0x10) == (uint32_t(kTaunt3DemoScriptId) << 16));
  const uint32_t match_ptr = fg.ReadBe32(row9 + 0x14);
  CHECK(match_ptr == kBuf + kBufTrainMatchOff + 2);
  CHECK(fg.ReadBe16(match_ptr) == kTaunt3MoveId);
  CHECK(fg.ReadBe16(match_ptr - 2) == 0xFFFF);

  // Row 10: shortcut row (8a).
  const uint32_t row10 = row9 + kCmdListRowBytes;
  CHECK(fg.ReadBe32(row10 + 0x00) == 0);
  CHECK(fg.ReadBe32(row10 + 0x0C) == kStr8a);

  // Original rows 9..10 (Taunt Counter + 2a) shifted cleanly to rows 11..12.
  for (uint32_t row = 0; row < 2; ++row) {
    const uint32_t base = kBuf + kBufSpecTableOff + (11 + row) * kCmdListRowBytes;
    CHECK(fg.ReadBe32(base + 0x00) == 0xA0000000u + 9 + row);
    CHECK(fg.ReadBe32(base + 0x0C) == 0xB0000000u + 9 + row);
  }
}

void TestCommandListRejectsUnexpectedHeader() {
  using namespace doa4::jannlee_taunt;
  FakeGuest fg;
  fg.SeedBe32(kCmdListSpecPtrAddr, 0x82DEAD00);
  fg.mem[kCmdListSpecCountAddr] = 99;

  Patcher patcher;
  const std::string err = patcher.InstallCommandList(fg.Bytes(), 0x10200000, fg.Protect());
  CHECK(!err.empty());
  CHECK(!patcher.ready());
  CHECK(fg.protect_calls == 0);
}

void TestPackFingerprintAndMirrorMatch() {
  using namespace doa4::jannlee_taunt;
  FakeGuest fg;
  SeedOrigCommandList(fg);

  Patcher patcher;
  constexpr uint32_t kBuf = 0x10300000;
  CHECK(patcher.InstallCommandList(fg.Bytes(), kBuf, fg.Protect()).empty());

  const auto bytes = fg.Bytes();

  // Other character pack is rejected.
  constexpr uint32_t kOtherPack = 0x20000000;
  fg.SeedBe32(kOtherPack + 0 * 4, 0x00000088);
  fg.SeedBe32(kOtherPack + 1 * 4, 0x00007000);  // different cmd table offset
  CHECK(!Patcher::IsRawJannLeePack(bytes, kOtherPack));

  // Two simultaneous Jann Lee packs (mirror match: P1 and P2).
  constexpr uint32_t kP1Pack = 0x21000000;
  constexpr uint32_t kP2Pack = 0x22000000;
  SeedRawJannLeePack(fg, kP1Pack);
  SeedRawJannLeePack(fg, kP2Pack);
  CHECK(Patcher::IsRawJannLeePack(bytes, kP1Pack));
  CHECK(Patcher::IsRawJannLeePack(bytes, kP2Pack));

  RebaseFakeJannLeePack(fg, kP1Pack);
  CHECK(!Patcher::IsRawJannLeePack(bytes, kP1Pack));  // already rebased
  CHECK(patcher.PatchRebasedPack(bytes, kP1Pack));

  RebaseFakeJannLeePack(fg, kP2Pack);
  CHECK(patcher.PatchRebasedPack(bytes, kP2Pack));

  const uint32_t p1_l26 = fg.ReadBe32(kP1Pack + kJanleeCmdTableOff + kCmdListIndexFPK * 4);
  const uint32_t p1_l27 = fg.ReadBe32(kP1Pack + kJanleeCmdTableOff + kCmdListIndexTauntBtn * 4);
  const uint32_t p2_l26 = fg.ReadBe32(kP2Pack + kJanleeCmdTableOff + kCmdListIndexFPK * 4);
  const uint32_t p2_l27 = fg.ReadBe32(kP2Pack + kJanleeCmdTableOff + kCmdListIndexTauntBtn * 4);

  // Mirror match uses distinct slots so P1 and P2 don't clobber each other.
  CHECK(p1_l26 != p2_l26);
  CHECK(p1_l27 != p2_l27);

  // Verify P1 list[26]: 3 original F+P+K taunts + 88 F+P+K + terminator.
  CHECK(fg.ReadBe32(p1_l26 + 0 * 4) == kP1Pack + 0x4971);
  CHECK(fg.ReadBe32(p1_l26 + 1 * 4) == kP1Pack + 0x4953);
  CHECK(fg.ReadBe32(p1_l26 + 2 * 4) == kP1Pack + 0x4963);
  const uint32_t ep_88fpk = fg.ReadBe32(p1_l26 + 3 * 4);
  CHECK(ep_88fpk == kBuf + kBufBytecode88FPKOff + 13);
  CHECK(fg.ReadBe32(p1_l26 + 4 * 4) == 0);
  // Check 88 F+P+K bytecode emits 0x0131 (lo=0x31, hi=0x01, op=0x22) and starts at 0x06 0x07.
  CHECK(fg.mem[ep_88fpk] == 0x06 && fg.mem[ep_88fpk - 1] == 0x07);
  CHECK(fg.mem[kBuf + kBufBytecode88FPKOff + 0] == 0x31);
  CHECK(fg.mem[kBuf + kBufBytecode88FPKOff + 1] == 0x01);
  CHECK(fg.mem[kBuf + kBufBytecode88FPKOff + 2] == 0x22);

  // Verify P2 list[27]: 6 directional original + 2 new 8a variants + neutral `a` LAST + 0.
  CHECK(fg.ReadBe32(p2_l27 + 0 * 4) == kP2Pack + 0x49c3);
  CHECK(fg.ReadBe32(p2_l27 + 5 * 4) == kP2Pack + 0x49b2);
  CHECK(fg.ReadBe32(p2_l27 + 6 * 4) == kBuf + kBufBytecode8aTapOff + 15);
  CHECK(fg.ReadBe32(p2_l27 + 7 * 4) == kBuf + kBufBytecode8aHoldOff + 10);
  CHECK(fg.ReadBe32(p2_l27 + 8 * 4) == kP2Pack + 0x4979);  // neutral `a` MUST stay last!
  CHECK(fg.ReadBe32(p2_l27 + 9 * 4) == 0);

  // Reloading P1 at the same address reuses P1's slot (no leak, P2 untouched).
  RebaseFakeJannLeePack(fg, kP1Pack);
  CHECK(patcher.PatchRebasedPack(bytes, kP1Pack));
  CHECK(fg.ReadBe32(kP1Pack + kJanleeCmdTableOff + kCmdListIndexFPK * 4) == p1_l26);
  CHECK(fg.ReadBe32(p2_l26 + 0 * 4) == kP2Pack + 0x4971);
}

}  // namespace

int main() {
  TestCommandListPatch();
  TestCommandListRejectsUnexpectedHeader();
  TestPackFingerprintAndMirrorMatch();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
