// See doa4_jannlee_taunt.h.

#include "doa4_jannlee_taunt.h"

#include <array>
#include <format>

namespace doa4::jannlee_taunt {

namespace {

void WriteBe16(const GuestBytes& guest, uint32_t addr, uint16_t v) {
  guest.Write(addr, uint8_t((v >> 8) & 0xFF));
  guest.Write(addr + 1, uint8_t(v & 0xFF));
}

void WriteBe32(const GuestBytes& guest, uint32_t addr, uint32_t v) {
  if (guest.write_be32) {
    guest.write_be32(addr, v);
    return;
  }
  guest.Write(addr, uint8_t((v >> 24) & 0xFF));
  guest.Write(addr + 1, uint8_t((v >> 16) & 0xFF));
  guest.Write(addr + 2, uint8_t((v >> 8) & 0xFF));
  guest.Write(addr + 3, uint8_t(v & 0xFF));
}

uint16_t ReadBe16(const GuestBytes& guest, uint32_t addr) {
  return uint16_t((uint16_t(guest.Read(addr)) << 8) | guest.Read(addr + 1));
}

void WriteBytes(const GuestBytes& guest, uint32_t addr, const uint8_t* data, size_t len) {
  for (size_t i = 0; i < len; ++i) {
    guest.Write(addr + uint32_t(i), data[i]);
  }
}

void ZeroBytes(const GuestBytes& guest, uint32_t addr, size_t len) {
  for (size_t i = 0; i < len; ++i) {
    guest.Write(addr + uint32_t(i), 0);
  }
}

// Command bytecodes (executed backwards from their last byte by sub_82301EC8).
//
// 88 F+P+K -> 0x0131 (identical structure to Jann Lee's 22 F+P+K for 0x0133,
// with direction 0x10 Down replaced by 0x20 Up and move ID 0x0133 -> 0x0131).
constexpr std::array<uint8_t, 14> kBytecode88FPK = {
    0x31, 0x01, 0x22,              // emit move 0x0131
    0x20, 0x09,                    // press Up (0x20)
    0x00, 0x00, 0x04,              // neutral
    0x20, 0x09,                    // press Up (0x20)
    0x20, 0x00,                    // window = 32 frames
    0x07, 0x06,                    // exact button press F+P+K (0x07)
};

// 8a (tap Up then Taunt button) -> 0x0131 (matches Jann Lee's 2a & Ayane's 8a).
constexpr std::array<uint8_t, 16> kBytecode8aTap = {
    0x31, 0x01, 0x22,              // emit move 0x0131
    0x00, 0x00, 0x04,              // neutral
    0x02, 0x00,                    // window = 2 frames
    0x20, 0x00, 0x03,              // Up (0x20)
    0x06, 0x00,                    // window = 6 frames
    0x00, 0x01, 0x02,              // Taunt button (0x0100)
};

// 8a (hold Up + Taunt button) -> 0x0131 (matches Jann Lee's 2a & Ayane's 8a).
constexpr std::array<uint8_t, 11> kBytecode8aHold = {
    0x31, 0x01, 0x22,              // emit move 0x0131
    0x20, 0x00, 0x05,              // hold Up (0x20)
    0x01, 0x00,                    // window = 1 frame
    0x00, 0x01, 0x02,              // Taunt button (0x0100)
};

// Japanese UTF-16BE name: "アピール３" (Appeal 3).
constexpr std::array<uint8_t, 12> kJpTaunt3Utf16Be = {
    0x30, 0xA2,  // ア
    0x30, 0xD4,  // ピ
    0x30, 0xFC,  // ー
    0x30, 0xEB,  // ル
    0xFF, 0x13,  // ３
    0x00, 0x00,
};

// Row index where Taunt 3 is inserted: right after Taunt 2 (rows 6..8) and
// before Taunt Counter (rows 9..10).
constexpr uint32_t kInsertAfterRowCount = 9;

}  // namespace

std::string Patcher::InstallCommandList(const GuestBytes& guest, uint32_t buf_addr,
                                        const ProtectFn& protect) {
  if (buf_addr == 0) return "null guest buffer";

  const uint32_t orig_ptr = guest.ReadBe32(kCmdListSpecPtrAddr);
  const uint8_t orig_count = guest.Read(kCmdListSpecCountAddr);
  if (orig_ptr != kOrigSpecTableAddr || orig_count != kOrigSpecRowCount) {
    return std::format("unexpected Jann Lee command list header: ptr={:#010x} count={}", orig_ptr,
                       orig_count);
  }

  ZeroBytes(guest, buf_addr, kGuestBufferSize);

  // 1. Copy rows 0..8 (Step moves, Taunt 1, Taunt 2) verbatim.
  for (uint32_t i = 0; i < kInsertAfterRowCount * kCmdListRowBytes; ++i) {
    guest.Write(buf_addr + kBufSpecTableOff + i, guest.Read(kOrigSpecTableAddr + i));
  }

  // 2. Write UTF-16BE Japanese string and Command Training move match sequence.
  //    sub_82728648 walks psVar5 backwards from +2 until it sees 0xFFFF (-1).
  WriteBytes(guest, buf_addr + kBufJpNameOff, kJpTaunt3Utf16Be.data(), kJpTaunt3Utf16Be.size());
  WriteBe16(guest, buf_addr + kBufTrainMatchOff + 0, 0xFFFF);
  WriteBe16(guest, buf_addr + kBufTrainMatchOff + 2, kTaunt3MoveId);

  // 3. Insert Row 9: Taunt 3 (88F+P+K) and Row 10: shortcut row (8a).
  const uint32_t row9 = buf_addr + kBufSpecTableOff + kInsertAfterRowCount * kCmdListRowBytes;
  WriteBe32(guest, row9 + 0x00, kStrTaunt3En);
  WriteBe32(guest, row9 + 0x04, buf_addr + kBufJpNameOff);
  WriteBe32(guest, row9 + 0x08, 0);
  WriteBe32(guest, row9 + 0x0C, kStr88FPK);
  WriteBe32(guest, row9 + 0x10, uint32_t(kTaunt3DemoScriptId) << 16);
  WriteBe32(guest, row9 + 0x14, buf_addr + kBufTrainMatchOff + 2);

  const uint32_t row10 = row9 + kCmdListRowBytes;
  WriteBe32(guest, row10 + 0x0C, kStr8a);

  // 4. Copy original rows 9..10 (Taunt Counter + 2a) to rows 11..12.
  const uint32_t tail_bytes = (kOrigSpecRowCount - kInsertAfterRowCount) * kCmdListRowBytes;
  for (uint32_t i = 0; i < tail_bytes; ++i) {
    guest.Write(row10 + kCmdListRowBytes + i,
                guest.Read(kOrigSpecTableAddr + kInsertAfterRowCount * kCmdListRowBytes + i));
  }

  // 5. Write the position-independent command bytecodes into the buffer.
  WriteBytes(guest, buf_addr + kBufBytecode88FPKOff, kBytecode88FPK.data(), kBytecode88FPK.size());
  WriteBytes(guest, buf_addr + kBufBytecode8aTapOff, kBytecode8aTap.data(), kBytecode8aTap.size());
  WriteBytes(guest, buf_addr + kBufBytecode8aHoldOff, kBytecode8aHold.data(),
             kBytecode8aHold.size());

  // 6. Patch default.xex's read-only Jann Lee command list pointer and count.
  const uint32_t patch_start = kCmdListSpecPtrAddr;
  const uint32_t patch_size = (kCmdListSpecCountAddr - kCmdListSpecPtrAddr) + 1;
  if (protect && !protect(patch_start, patch_size, true)) {
    return std::format("could not make {:#010x} (+{}) writable", patch_start, patch_size);
  }
  WriteBe32(guest, kCmdListSpecPtrAddr, buf_addr + kBufSpecTableOff);
  guest.Write(kCmdListSpecCountAddr, kNewSpecRowCount);
  if (protect && !protect(patch_start, patch_size, false)) {
    buf_addr_ = buf_addr;
    return std::format("patched, but could not restore read-only on {:#010x}", patch_start);
  }

  buf_addr_ = buf_addr;
  return {};
}

bool Patcher::IsRawJannLeePack(const GuestBytes& guest, uint32_t pack_addr) {
  if (pack_addr == 0) return false;
  if (guest.ReadBe32(pack_addr + 0 * 4) != kJanleeMoveTableOff) return false;
  if (guest.ReadBe32(pack_addr + 1 * 4) != kJanleeCmdTableOff) return false;
  if (guest.ReadBe32(pack_addr + 2 * 4) != kJanleeAttackTableOff) return false;
  if (guest.ReadBe32(pack_addr + 9 * 4) != kJanleeAiTableOff) return false;

  const uint32_t rec = pack_addr + kJanleeMoveTableOff + uint32_t(kTaunt3MoveId) * 10;
  return ReadBe16(guest, rec + 0) == kTaunt3AnimId && guest.Read(rec + 4) == kTaunt3MoveType;
}

uint32_t Patcher::SelectSlot(uint32_t pack_addr) {
  for (uint32_t i = 0; i < kSlotCount; ++i) {
    if (slot_pack_addrs_[i] == pack_addr) return i;
  }
  const uint32_t slot = next_slot_;
  next_slot_ = (next_slot_ + 1) % kSlotCount;
  slot_pack_addrs_[slot] = pack_addr;
  return slot;
}

bool Patcher::PatchRebasedPack(const GuestBytes& guest, uint32_t pack_addr) {
  std::lock_guard<std::mutex> lock(mu_);
  if (buf_addr_ == 0 || pack_addr == 0) return false;

  const uint32_t cmd_table = guest.ReadBe32(pack_addr + 1 * 4);
  if (cmd_table != pack_addr + kJanleeCmdTableOff) return false;

  const uint32_t list26_cell = cmd_table + kCmdListIndexFPK * 4;
  const uint32_t list27_cell = cmd_table + kCmdListIndexTauntBtn * 4;
  const uint32_t orig_list26 = guest.ReadBe32(list26_cell);
  const uint32_t orig_list27 = guest.ReadBe32(list27_cell);
  if (orig_list26 == 0 || orig_list27 == 0) return false;

  // Read original rebased pointers and verify expected list lengths.
  std::array<uint32_t, kOrigList26Entries> l26{};
  for (uint32_t i = 0; i < kOrigList26Entries; ++i) {
    l26[i] = guest.ReadBe32(orig_list26 + i * 4);
    if (l26[i] == 0) return false;
  }
  if (guest.ReadBe32(orig_list26 + kOrigList26Entries * 4) != 0) return false;

  std::array<uint32_t, kOrigList27Entries> l27{};
  for (uint32_t i = 0; i < kOrigList27Entries; ++i) {
    l27[i] = guest.ReadBe32(orig_list27 + i * 4);
    if (l27[i] == 0) return false;
  }
  if (guest.ReadBe32(orig_list27 + kOrigList27Entries * 4) != 0) return false;

  const uint32_t slot = SelectSlot(pack_addr);
  const uint32_t slot_base = buf_addr_ + kBufSlotsOff + slot * kSlotStride;
  const uint32_t new_list26 = slot_base;
  const uint32_t new_list27 = slot_base + (kOrigList26Entries + 2) * 4;  // +20 bytes

  const uint32_t ep_88fpk = buf_addr_ + kBufBytecode88FPKOff + uint32_t(kBytecode88FPK.size() - 1);
  const uint32_t ep_8a_tap = buf_addr_ + kBufBytecode8aTapOff + uint32_t(kBytecode8aTap.size() - 1);
  const uint32_t ep_8a_hold =
      buf_addr_ + kBufBytecode8aHoldOff + uint32_t(kBytecode8aHold.size() - 1);

  // list[26]: keep all 3 original F+P+K taunts, then append 88 F+P+K.
  for (uint32_t i = 0; i < kOrigList26Entries; ++i) {
    WriteBe32(guest, new_list26 + i * 4, l26[i]);
  }
  WriteBe32(guest, new_list26 + kOrigList26Entries * 4, ep_88fpk);
  WriteBe32(guest, new_list26 + (kOrigList26Entries + 1) * 4, 0);

  // list[27]: keep the 6 directional Taunt-button entries (2a, 6a, 4a), insert
  // both 8a variants before the neutral `a` catch-all (l27[6]), then neutral `a`.
  uint32_t dst = 0;
  for (uint32_t i = 0; i < kOrigList27Entries - 1; ++i) {
    WriteBe32(guest, new_list27 + (dst++) * 4, l27[i]);
  }
  WriteBe32(guest, new_list27 + (dst++) * 4, ep_8a_tap);
  WriteBe32(guest, new_list27 + (dst++) * 4, ep_8a_hold);
  WriteBe32(guest, new_list27 + (dst++) * 4, l27[kOrigList27Entries - 1]);
  WriteBe32(guest, new_list27 + (dst++) * 4, 0);

  WriteBe32(guest, list26_cell, new_list26);
  WriteBe32(guest, list27_cell, new_list27);
  return true;
}

Patcher& GlobalPatcher() {
  static Patcher instance;
  return instance;
}

}  // namespace doa4::jannlee_taunt
