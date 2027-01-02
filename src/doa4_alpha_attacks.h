// Alpha-152's wholesale Dead or Alive Dimensions moveset loader and per-slot switcher.
//
// tools/alpha152_dimensions.py converts the player's own decrypted Dead or Alive Dimensions image
// (/bin/alpha.bin and /bin/alpha.mot, animations < 1000) wholesale into alpha152_dimensions.bin
// (magic "A152DIM2"). This header relocates that bundle into guest memory once and switches each
// Alpha-152 load slot cleanly between DOA4's untouched vanilla pack and the wholesale Dimensions
// pack via kPackPointers[slot][0..32] + per-slot animation pointers [0..999] (leaving universal
// 1000+ throw-victim animations and DOA4's original alpha.bin bytes completely untouched).
//
// Header-only and free of the SDK, for tests/host/alpha_attacks_host_test.cpp.
#pragma once

#include <array>
#include <cstdint>
#include <set>
#include <vector>

#include "doa4_alpha_balance.h"
#include "doa4_guest.h"

namespace doa4::alpha_attacks {

namespace ab = doa4::alpha_balance;

inline constexpr char kBundleMagic[8] = {'A', '1', '5', '2', 'D', 'I', 'M', '2'};
inline constexpr uint32_t kBundleHeaderSize = 16;
inline constexpr uint32_t kMaxFileSize = 4u * 1024u * 1024u;
inline constexpr uint32_t kHeaderFields = 33;
inline constexpr uint32_t kAnimationField = 22;
inline constexpr uint32_t kAnimationChannels = 44;
inline constexpr uint32_t kLocalAnimLimit = 1000;
inline constexpr uint32_t kScriptSlots = 1024;
inline constexpr uint32_t kNone = 0xFFFFFFFFu;

// Per-slot guest save area: 4 bytes for the saved animation-table address + 1000 be32 original pointers.
inline constexpr uint32_t kSlotSaveStride = 0x1000;  // 4 + 4000 = 4004 <= 4096
inline constexpr uint32_t kSlotSaveBufferSize = kSlotSaveStride * ab::kSlots;

// DOA4 vanilla attack rows (0..200) supply authentic Xbox 360 hit-spark/SFX tails (+0x34..+0x3F).
inline constexpr uint32_t kDoa4AttackRowsOffset = 0x2170;
inline constexpr uint32_t kDoa4AttackRowCount = 201;
inline constexpr uint32_t kAttackRowSize = 0x40;
inline constexpr uint32_t kAttackTailOffset = 0x34;
inline constexpr uint32_t kAttackTailSize = 12;

namespace detail {

inline uint32_t GetBe32(const std::vector<uint8_t>& bytes, uint32_t at) {
  return (uint32_t(bytes[at]) << 24) | (uint32_t(bytes[at + 1]) << 16) |
         (uint32_t(bytes[at + 2]) << 8) | uint32_t(bytes[at + 3]);
}

inline void PutBe32(std::vector<uint8_t>& bytes, uint32_t at, uint32_t value) {
  bytes[at] = uint8_t(value >> 24);
  bytes[at + 1] = uint8_t(value >> 16);
  bytes[at + 2] = uint8_t(value >> 8);
  bytes[at + 3] = uint8_t(value);
}

inline void WriteBe32(const GuestBytes& g, uint32_t address, uint32_t value) {
  g.Write(address, uint8_t(value >> 24));
  g.Write(address + 1, uint8_t(value >> 16));
  g.Write(address + 2, uint8_t(value >> 8));
  g.Write(address + 3, uint8_t(value));
}

}  // namespace detail

struct Bundle {
  uint32_t pack_addr = 0;
  uint32_t pack_size = 0;
  std::array<uint32_t, kHeaderFields> hdr = {};       // file-relative offsets; 0 = keep DOA4's live pointer
  std::array<uint32_t, kLocalAnimLimit> anims = {};   // guest address of each DOAD anim's 44-entry channel table
  uint32_t anim_count = 0;

  bool Ready() const { return pack_addr != 0 && hdr[0] != 0; }
};

// Relocates an A152DIM2 file in place for guest address `address` (4-aligned) and fills `out`.
// Returns false if the file is corrupt, truncated, or not A152DIM2.
inline bool Relocate(std::vector<uint8_t>& file, uint32_t address, Bundle* out) {
  using namespace detail;
  if (out == nullptr || address == 0 || address % 4 != 0) return false;
  if (file.size() < kBundleHeaderSize + 4 * kHeaderFields || file.size() > kMaxFileSize) return false;
  for (uint32_t i = 0; i < 8; ++i) {
    if (file[i] != uint8_t(kBundleMagic[i])) return false;
  }

  const uint32_t pack_size = GetBe32(file, 8);
  const uint32_t anim_count = GetBe32(file, 12);
  if (pack_size < 0x88 || pack_size % 4 != 0 || uint64_t(kBundleHeaderSize) + pack_size > file.size()) return false;
  if (anim_count > kLocalAnimLimit) return false;

  const uint32_t pack_off = kBundleHeaderSize;
  const uint32_t pack_addr = address + pack_off;

  Bundle result;
  result.pack_addr = pack_addr;
  result.pack_size = pack_size;

  for (uint32_t i = 0; i < kHeaderFields; ++i) {
    const uint32_t off = GetBe32(file, pack_off + 4 * i);
    if (off >= pack_size) return false;
    result.hdr[i] = off;
  }
  // Core gameplay tables must be present; DOA4-preserved tables (AI/hitboxes/anim-table/X360 extras) must be 0.
  for (const uint32_t req : {0u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 20u, 21u, 25u, 27u, 28u, 30u, 31u, 32u}) {
    if (result.hdr[req] == 0) return false;
  }
  for (const uint32_t keep : {9u, 10u, 11u, 12u, 13u, 14u, 15u, 16u, 17u, 18u, 19u, 22u, 23u, 24u, 26u, 29u}) {
    if (result.hdr[keep] != 0) return false;
  }
  if (result.hdr[0] != 0x88) return false;
  if (result.hdr[2] + kDoa4AttackRowCount * kAttackRowSize > pack_size) return false;

  // Relocate header fields 0..32 (mirrors sub_823FB900).
  for (uint32_t i = 0; i < kHeaderFields; ++i) {
    if (result.hdr[i] != 0) PutBe32(file, pack_off + 4 * i, pack_addr + result.hdr[i]);
  }

  // Relocate hdr[1] command list pointers and each list's program pointers.
  {
    std::set<uint32_t> done;
    uint32_t cell = result.hdr[1];
    while (true) {
      if (cell + 4 > pack_size) return false;
      const uint32_t list_off = GetBe32(file, pack_off + cell);
      if (list_off == 0) break;
      if (list_off >= pack_size || list_off % 4 != 0) return false;
      PutBe32(file, pack_off + cell, pack_addr + list_off);
      if (done.insert(list_off).second) {
        uint32_t p = list_off;
        while (true) {
          if (p + 4 > pack_size) return false;
          const uint32_t prog_off = GetBe32(file, pack_off + p);
          if (prog_off == 0) break;
          if (prog_off >= pack_size) return false;
          PutBe32(file, pack_off + p, pack_addr + prog_off);
          p += 4;
        }
      }
      cell += 4;
    }
  }

  // Relocate pointer-bearing record arrays (hdr[4] stride 32 +4, hdr[6] stride 24 +8, hdr[7] stride 24 +8).
  const auto relocate_records = [&](uint32_t start, uint32_t stride, uint32_t ptr_off) -> bool {
    uint32_t pos = start;
    while (true) {
      if (pos + stride > pack_size) return false;
      const uint32_t target = GetBe32(file, pack_off + pos + ptr_off);
      if (target == kNone) return true;
      if (target >= pack_size) return false;
      PutBe32(file, pack_off + pos + ptr_off, pack_addr + target);
      pos += stride;
    }
  };
  if (!relocate_records(result.hdr[4], 32, 4)) return false;
  if (!relocate_records(result.hdr[6], 24, 8)) return false;
  if (!relocate_records(result.hdr[7], 24, 8)) return false;

  // Relocate hdr[21] 1024-entry move script pointer table.
  if (result.hdr[21] + 4 * kScriptSlots > pack_size) return false;
  for (uint32_t i = 0; i < kScriptSlots; ++i) {
    const uint32_t at = pack_off + result.hdr[21] + 4 * i;
    const uint32_t off = GetBe32(file, at);
    if (off == 0) continue;
    if (off >= pack_size) return false;
    PutBe32(file, at, pack_addr + off);
  }

  // Relocate all converted DOAD animations (< 1000).
  uint32_t pos = pack_off + pack_size;
  for (uint32_t i = 0; i < anim_count; ++i) {
    if (uint64_t(pos) + 12 > file.size()) return false;
    const uint32_t anim_id = GetBe32(file, pos);
    const uint32_t block_size = GetBe32(file, pos + 4);
    const uint32_t table_off = GetBe32(file, pos + 8);
    pos += 12;
    if (anim_id >= kLocalAnimLimit || result.anims[anim_id] != 0) return false;
    if (block_size % 4 != 0 || table_off % 4 != 0 || table_off + 4 * kAnimationChannels != block_size) return false;
    if (uint64_t(pos) + block_size > file.size()) return false;
    const uint32_t block_guest = address + pos;
    for (uint32_t c = 0; c < kAnimationChannels; ++c) {
      const uint32_t at = pos + table_off + 4 * c;
      const uint32_t rel = GetBe32(file, at);
      if (rel == kNone) continue;
      if (rel >= table_off || rel % 2 != 0) return false;
      PutBe32(file, at, block_guest + rel);
    }
    result.anims[anim_id] = block_guest + table_off;
    pos += block_size;
  }
  if (pos != file.size()) return false;
  result.anim_count = anim_count;

  *out = result;
  return true;
}

enum class Result : uint8_t { kNothing, kToDimensions, kToDoa4 };

// True when `slot`'s live pack pointers currently point at the wholesale Dimensions pack.
inline bool IsDimensionsActive(const GuestBytes& g, uint32_t slot, const Bundle& bundle) {
  if (!bundle.Ready() || slot >= ab::kSlots) return false;
  return g.ReadBe32(ab::kPackPointers + slot * ab::kPackPointersStride) == bundle.pack_addr + bundle.hdr[0];
}

// Brings fighter `side` (0 or 1) to her wholesale Dimensions moveset or restores her untouched vanilla DOA4
// moveset according to ab::Wanted(on, human, mode).
inline Result StepSide(const GuestBytes& g, uint32_t side, bool on, const Bundle& bundle, uint32_t slot_save_buf) {
  using namespace detail;
  if (!bundle.Ready() || slot_save_buf == 0 || side >= ab::kSides) return Result::kNothing;
  const uint32_t fighter = ab::kFighters + side * ab::kFighterStride;
  if (g.Read(fighter + ab::kFighterActiveOffset) == 0) return Result::kNothing;
  const uint32_t slot = g.Read(fighter + ab::kFighterSlotOffset);
  if (!ab::IsAlphaPack(g, slot)) return Result::kNothing;

  const bool want = ab::Wanted(on, g.Read(fighter + ab::kFighterHumanOffset) == 1, g.Read(ab::kGameModeAddr));
  const bool active = IsDimensionsActive(g, slot, bundle);
  if (want == active) return Result::kNothing;

  const uint32_t vanilla_pack = g.ReadBe32(ab::kPackBuffers + slot * ab::kPackBuffersStride);
  const uint32_t ptr_base = ab::kPackPointers + slot * ab::kPackPointersStride;
  const uint32_t save_addr = slot_save_buf + slot * kSlotSaveStride;
  const uint32_t cells = g.ReadBe32(ptr_base + 4 * kAnimationField);

  if (want) {
    // Inherit DOA4's authentic Xbox 360 hit-spark/SFX tails (+0x34..+0x3F) for attack rows 0..200 once.
    const uint32_t dst_atks = bundle.pack_addr + bundle.hdr[2];
    const uint32_t src_atks = vanilla_pack + kDoa4AttackRowsOffset;
    if (g.ReadBe32(dst_atks + kAttackTailOffset) != g.ReadBe32(src_atks + kAttackTailOffset) ||
        g.ReadBe32(dst_atks + kAttackTailOffset + 4) != g.ReadBe32(src_atks + kAttackTailOffset + 4)) {
      for (uint32_t row = 0; row < kDoa4AttackRowCount; ++row) {
        const uint32_t d = dst_atks + row * kAttackRowSize + kAttackTailOffset;
        const uint32_t s = src_atks + row * kAttackRowSize + kAttackTailOffset;
        for (uint32_t b = 0; b < kAttackTailSize; ++b) g.Write(d + b, g.Read(s + b));
      }
    }

    // Save the slot's vanilla animation pointers [0..999] and install DOAD's local animations (< 1000).
    // Slots 1000+ (universal throw-victim animations) are never touched.
    if (cells != 0) {
      WriteBe32(g, save_addr, cells);
      for (uint32_t a = 0; a < kLocalAnimLimit; ++a) {
        const uint32_t orig = g.ReadBe32(cells + 4 * a);
        WriteBe32(g, save_addr + 4 + 4 * a, orig);
        if (bundle.anims[a] != 0) WriteBe32(g, cells + 4 * a, bundle.anims[a]);
      }
    } else {
      WriteBe32(g, save_addr, 0);
    }

    // Point replaced gameplay tables at the wholesale Dimensions pack; keep DOA4's AI/hitbox/X360 pointers.
    for (uint32_t i = 0; i < kHeaderFields; ++i) {
      if (bundle.hdr[i] != 0) WriteBe32(g, ptr_base + 4 * i, bundle.pack_addr + bundle.hdr[i]);
    }
    return Result::kToDimensions;
  }

  // Restore vanilla DOA4 animation pointers [0..999] if this slot's animation table is still the one we patched.
  if (cells != 0 && g.ReadBe32(save_addr) == cells) {
    for (uint32_t a = 0; a < kLocalAnimLimit; ++a) {
      if (bundle.anims[a] != 0) WriteBe32(g, cells + 4 * a, g.ReadBe32(save_addr + 4 + 4 * a));
    }
  }
  WriteBe32(g, save_addr, 0);

  // Restore all replaced pack table pointers from DOA4's untouched vanilla pack header.
  for (uint32_t i = 0; i < kHeaderFields; ++i) {
    if (bundle.hdr[i] != 0) WriteBe32(g, ptr_base + 4 * i, g.ReadBe32(vanilla_pack + 4 * i));
  }
  return Result::kToDoa4;
}

}  // namespace doa4::alpha_attacks
