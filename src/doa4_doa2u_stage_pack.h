// A stage file stored smaller without losing a byte (tools/doa2u_stage_pack.py writes it): the game reads the original
// bytes at any offset, and only the blocks it asks for are unpacked. No SDK types, so the host test
// (tests/host/doa2u_stage_pack_host_test.cpp) runs the same code as the game.
//
// Little-endian:
//   0x00  "D2SP"   0x04 version 1   0x08 block size   0x0C block count   0x10 u64 original size
//   0x18  CRC-32 of the header (the CRC itself taken as 0) and the table
//   0x1C  the table, 12 bytes a block: packed size, CRC-32 of the original block, layout
//   then the packed blocks back to back, to the end of the file.
// Every block but the last holds "block size" original bytes. A packed block is a zlib stream, or the bytes themselves
// when that is not smaller. Layouts other than 0 put bytes of one kind next to each other before zlib, which packs
// textures better: the block is cut into records, and each column of the record is stored in one piece.
#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <utility>
#include <vector>

#include "doa4_afs_overlay.h"
#include "miniz.h"

namespace doa4::doa2u_stages {

class PackedSource final : public afs::Source {
 public:
  static constexpr uint32_t kVersion = 1u;
  static constexpr uint32_t kHeaderSize = 0x1Cu;
  static constexpr uint32_t kMaxBlock = 4u << 20;

  // Column widths of a layout's record; a record ends at the first 0.
  using Layout = std::array<uint8_t, 4>;
  static constexpr std::array<Layout, 5> kLayouts = {{
      {0, 0, 0, 0},  // as it is
      {1, 1, 1, 1},  // 32-bit pixels
      {2, 2, 2, 2},  // DXT1 and vertex halves
      {4, 4, 0, 0},  // DXT1: colours, then picks
      {2, 6, 4, 4},  // DXT5: alphas, picks, colours, picks
  }};

  // Null when `packed` is not a whole, undamaged pack.
  static std::shared_ptr<PackedSource> Open(std::shared_ptr<const afs::Source> packed) {
    uint8_t h[kHeaderSize];
    if (!packed || !packed->Read(0, h, sizeof(h)) || std::memcmp(h, "D2SP", 4) != 0 || Le32(h + 4) != kVersion) {
      return nullptr;
    }
    const uint64_t block = Le32(h + 8);
    const uint64_t count = Le32(h + 12);
    const uint64_t size = Le32(h + 16) | (uint64_t(Le32(h + 20)) << 32);
    if (block == 0 || block > kMaxBlock || size == 0 || size >= afs::kEntryLimit || count != (size + block - 1) / block) {
      return nullptr;
    }
    if (count * 12 > packed->size()) return nullptr;  // before the memory for it is asked for
    std::vector<uint8_t> table(size_t(count) * 12);
    if (!packed->Read(kHeaderSize, table.data(), table.size())) return nullptr;
    const uint32_t want = Le32(h + 24);
    std::memset(h + 24, 0, 4);
    if (Crc(table.data(), table.size(), Crc(h, sizeof(h))) != want) return nullptr;

    std::shared_ptr<PackedSource> s(new PackedSource(std::move(packed), size, uint32_t(block)));
    uint64_t at = kHeaderSize + table.size();
    for (uint64_t i = 0; i < count; ++i) {
      const uint8_t* e = table.data() + i * 12;
      const Block b{at, Le32(e), Le32(e + 4), Le32(e + 8)};
      if (b.packed == 0 || b.packed > s->BlockBytes(i) || b.layout >= kLayouts.size()) return nullptr;
      at += b.packed;
      s->blocks_.push_back(b);
    }
    return at == s->packed_->size() ? s : nullptr;
  }

  uint64_t size() const override { return size_; }

  bool Read(uint64_t offset, void* dst, size_t n) const override {
    if (offset > size_ || n > size_ - offset) return false;
    auto* out = static_cast<uint8_t*>(dst);
    std::lock_guard<std::mutex> lk(mutex_);
    while (n > 0) {
      const std::vector<uint8_t>* b = Get(offset / block_);
      if (!b) return false;
      const size_t in = size_t(offset % block_);
      const size_t take = std::min(n, b->size() - in);
      std::memcpy(out, b->data() + in, take);
      out += take;
      offset += take;
      n -= take;
    }
    return true;
  }

 private:
  struct Block {
    uint64_t at;
    uint32_t packed, crc, layout;
  };
  struct Kept {
    uint64_t block = ~uint64_t(0);
    uint64_t used = 0;
    std::vector<uint8_t> bytes;
  };

  PackedSource(std::shared_ptr<const afs::Source> packed, uint64_t size, uint32_t block)
      : packed_(std::move(packed)), size_(size), block_(block) {}

  static uint32_t Le32(const uint8_t* p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
  }
  static uint32_t Crc(const uint8_t* p, size_t n, uint32_t from = 0) { return uint32_t(mz_crc32(from, p, n)); }

  size_t BlockBytes(uint64_t i) const { return size_t(std::min<uint64_t>(block_, size_ - i * block_)); }

  // Puts the columns back where they were. The bytes after the last whole record were never moved.
  static void Undo(uint32_t layout, const std::vector<uint8_t>& from, std::vector<uint8_t>& to) {
    size_t record = 0;
    for (uint8_t w : kLayouts[layout]) record += w;
    const size_t records = from.size() / record;
    const uint8_t* src = from.data();
    size_t column = 0;
    for (uint8_t w : kLayouts[layout]) {
      uint8_t* d = to.data() + column;
      for (size_t r = 0; w && r < records; ++r, d += record, src += w) {
        for (uint8_t k = 0; k < w; ++k) d[k] = src[k];
      }
      column += w;
    }
    std::memcpy(to.data() + records * record, src, from.size() - records * record);
  }

  // The caller holds mutex_. Two blocks are kept: the game reads a file in small pieces, front to back.
  const std::vector<uint8_t>* Get(uint64_t i) const {
    for (Kept& k : kept_) {
      if (k.block == i) {
        k.used = ++clock_;
        return &k.bytes;
      }
    }
    Kept& k = kept_[0].used <= kept_[1].used ? kept_[0] : kept_[1];
    k.block = ~uint64_t(0);
    const Block& b = blocks_[size_t(i)];
    const size_t n = BlockBytes(i);
    std::vector<uint8_t> raw(b.packed);
    if (!packed_->Read(b.at, raw.data(), raw.size())) return nullptr;
    if (b.packed != n) {
      std::vector<uint8_t> plain(n);
      mz_ulong got = mz_ulong(n);
      if (mz_uncompress(plain.data(), &got, raw.data(), mz_ulong(raw.size())) != MZ_OK || got != n) return nullptr;
      raw = std::move(plain);
    }
    if (b.layout == 0) {
      k.bytes = std::move(raw);
    } else {
      k.bytes.resize(n);
      Undo(b.layout, raw, k.bytes);
    }
    if (Crc(k.bytes.data(), n) != b.crc) return nullptr;
    k.block = i;
    k.used = ++clock_;
    return &k.bytes;
  }

  std::shared_ptr<const afs::Source> packed_;
  uint64_t size_;
  uint32_t block_;
  std::vector<Block> blocks_;
  mutable std::mutex mutex_;
  mutable std::array<Kept, 2> kept_;
  mutable uint64_t clock_ = 0;
};

}  // namespace doa4::doa2u_stages
