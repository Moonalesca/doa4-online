// Base-kit restoration of Jann Lee's CPU-only taunt (move 0x131, anim 0x006f).
//
// In retail DOA4, move 0x131 exists in janlee.bin along with AI script 0x0131
// (305), which the CPU triggers 50% of the time after its PPPP juggle script
// (script 263 -> script 298 -> tab6[3] -> script 305 -> move 0x131), but it
// has no entry in Jann Lee's human command lists (sec[1] list[26] / list[27])
// or his Command List UI table.
//
// This module permanently exposes move 0x131 as Taunt 3 on 88 F+P+K and 8a
// (both unused by Jann Lee, leaving Taunt 1, Taunt 2, and Taunt Counter
// untouched):
//   1. InstallCommandList(): copies Jann Lee's 11-row Special/Taunts command
//      list (0x82B9D080) into a 4 KiB guest buffer, inserts Taunt 3 (88F+P+K
//      + 8a) after Taunt 2 (13 rows total), writes the command bytecodes and
//      Command Training match sequence, and updates 0x8215A8F8 / 0x8215A904.
//   2. IsRawJannLeePack() + PatchRebasedPack(): called around sub_823FB900
//      whenever janlee.bin is loaded and rebased, appending 88 F+P+K to
//      list[26] and inserting both 8a variants before neutral `a` in list[27].

#pragma once

#include <cstdint>
#include <functional>
#include <mutex>
#include <string>

#include "doa4_guest.h"

namespace doa4::jannlee_taunt {

using ProtectFn = std::function<bool(uint32_t address, uint32_t size, bool writable)>;

// Size of the persistent read/write guest buffer required by this module.
inline constexpr uint32_t kGuestBufferSize = 0x1000;

// Retail default.xex addresses for Jann Lee's Special/Taunts Command List.
inline constexpr uint32_t kCmdListSpecPtrAddr = 0x8215A8F8;     // u32* -> 0x82B9D080
inline constexpr uint32_t kCmdListSpecCountAddr = 0x8215A904;   // u8   == 11
inline constexpr uint32_t kOrigSpecTableAddr = 0x82B9D080;
inline constexpr uint32_t kCmdListRowBytes = 0x30;
inline constexpr uint8_t kOrigSpecRowCount = 11;
inline constexpr uint8_t kNewSpecRowCount = 13;

// Existing UTF-16BE UI strings in default.xex.
inline constexpr uint32_t kStrTaunt3En = 0x822B83D4;      // L"Taunt 3"
inline constexpr uint32_t kStr88FPK = 0x822AB604;         // L"88F+P+K"
inline constexpr uint32_t kStr8a = 0x822AB5FC;            // L"8a"

// Jann Lee move / AI demo script ID for the CPU-only taunt.
inline constexpr uint16_t kTaunt3MoveId = 0x0131;
inline constexpr uint16_t kTaunt3AnimId = 0x006F;
inline constexpr uint8_t kTaunt3MoveType = 13;
inline constexpr uint16_t kTaunt3DemoScriptId = 0x0131;   // script[305]: [(0, 0x131), (0x22, 0)]

// Raw janlee.bin section offsets (before sub_823FB900 rebases them).
inline constexpr uint32_t kJanleeMoveTableOff = 0x00000088;
inline constexpr uint32_t kJanleeCmdTableOff = 0x00005BE0;
inline constexpr uint32_t kJanleeAttackTableOff = 0x000018D0;
inline constexpr uint32_t kJanleeAiTableOff = 0x0000839C;

inline constexpr uint32_t kCmdListIndexFPK = 26;
inline constexpr uint32_t kCmdListIndexTauntBtn = 27;
inline constexpr uint32_t kOrigList26Entries = 3;
inline constexpr uint32_t kOrigList27Entries = 7;

// Layout inside the 4 KiB persistent guest buffer (base = buf_addr).
inline constexpr uint32_t kBufSpecTableOff = 0x000;       // 13 * 0x30 = 0x270 bytes
inline constexpr uint32_t kBufJpNameOff = 0x280;          // L"アピール３" (UTF-16BE)
inline constexpr uint32_t kBufTrainMatchOff = 0x2A0;      // {0xFFFF, 0x0131}; p5 = +0x2A2
inline constexpr uint32_t kBufBytecode88FPKOff = 0x2B0;   // 14 bytes (ep = +0x2BD)
inline constexpr uint32_t kBufBytecode8aTapOff = 0x2C0;   // 16 bytes (ep = +0x2CF)
inline constexpr uint32_t kBufBytecode8aHoldOff = 0x2D0;  // 11 bytes (ep = +0x2DA)
inline constexpr uint32_t kBufSlotsOff = 0x300;           // 4 slots * 0x40 bytes
inline constexpr uint32_t kSlotCount = 4;
inline constexpr uint32_t kSlotStride = 0x40;             // list26 (20B) @ +0, list27 (40B) @ +20

// Stateful installer/patcher. One instance lives in the process (for hooks);
// host tests construct their own instances against a fake GuestBytes map.
class Patcher {
 public:
  // Populates `buf_addr` (kGuestBufferSize writable guest bytes) with the
  // expanded Special/Taunts command list and command bytecodes, then patches
  // default.xex's read-only Jann Lee command list pointer and row count.
  // Returns an empty string on success, or an error description on failure.
  std::string InstallCommandList(const GuestBytes& guest, uint32_t buf_addr,
                                 const ProtectFn& protect);

  // Checks the un-rebased header and move 0x131 record of a fighter .bin pack
  // before sub_823FB900 runs. Returns true iff it is retail janlee.bin.
  static bool IsRawJannLeePack(const GuestBytes& guest, uint32_t pack_addr);

  // Patches a freshly rebased janlee.bin pack in place so list[26] includes
  // 88 F+P+K -> 0x131 and list[27] includes both 8a variants -> 0x131 (placed
  // before neutral `a`). Safe across mirror matches, tag mode, and reloads.
  bool PatchRebasedPack(const GuestBytes& guest, uint32_t pack_addr);

  bool ready() const { return buf_addr_ != 0; }
  uint32_t buf_addr() const { return buf_addr_; }

 private:
  uint32_t SelectSlot(uint32_t pack_addr);

  uint32_t buf_addr_ = 0;
  uint32_t slot_pack_addrs_[kSlotCount] = {0, 0, 0, 0};
  uint32_t next_slot_ = 0;
  std::mutex mu_;
};

// Process-wide instance shared between DeadOrAlive4App::SetUpExtras() and the
// sub_823FB900 hook in doa4_jannlee_taunt_hooks.cpp.
Patcher& GlobalPatcher();

}  // namespace doa4::jannlee_taunt
