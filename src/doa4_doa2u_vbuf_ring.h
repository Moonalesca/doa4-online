// Several copies of every vertex buffer the DOA2U stage code rewrites (retail DOA2U keeps two of its bending models).
// No game or SDK types, so the host test (tests/host/doa2u_vbuf_ring_host_test.cpp) runs the same code as the game.
//
// The game draws a frame twice, left half then right half, and the GPU thread reads vertex data only then, up to a frame
// after the draw was recorded. With one buffer the next pose lands between those reads: the model is cut at the middle
// of the screen and moves in uneven steps (notes/research/raptor_centre_seam_2026-11-22.md).
//
// So the stage code keeps writing the buffer that came with the stage (the source), which is never drawn. Before each
// draw, a source that changed is copied into the next slot and the game's vertex buffer header is pointed there. The
// draw's commands hold that slot's address, and the slot stays as it is for the next kSlots - 1 changes.
#pragma once

#include <cstdint>
#include <cstring>
#include <vector>

#include "doa4_doa2u_stage_guards.h"
#include "rollback/rb_announce.h"

namespace doa4::doa2u_stages {

class VbufRing {
 public:
  static constexpr uint32_t kSlots = 4u;
  static constexpr uint32_t kFetchOff = 0x0Cu;  // D3dVertexBuffer: address, with the fetch type in the low two bits
  static constexpr uint32_t kPage = 0x1000u;    // uploads and write watches work on whole pages

  // Guest memory for the slots, page aligned, set once.
  void SetArena(uint32_t addr, uint32_t size) {
    arena_ = addr;
    arena_size_ = size;
  }
  bool HasArena() const { return arena_ != 0u; }
  bool Empty() const { return entries_.empty(); }
  uint32_t UsedBytes() const { return used_; }

  // The address the buffer had before it was pointed at a slot; `fetch` itself if it never was. 0: it points at a slot
  // this ring no longer knows, so nothing may be written or kept from it.
  uint32_t SourceFetch(uint32_t vb, uint32_t fetch) const {
    if (!InArena(fetch)) return fetch;
    const Entry* e = Find(vb);
    return (e != nullptr && fetch == Shown(*e)) ? e->fetch : 0u;
  }

  // Before a draw. False: `vb` is not in the ring (or the stage was loaded again) and needs Add.
  // Rollback may rewind the guest header to an older slot of the same entry while host `cur` stays ahead;
  // accept any of `e`'s own slots and advance/re-point the header so animation never freezes after a rewind.
  bool Publish(uint8_t* base, uint32_t vb) {
    Entry* e = Find(vb);
    if (e == nullptr) return false;
    const uint32_t fetch = guards::ReadBe32(base, vb + kFetchOff);
    if (!OwnsFetch(*e, fetch)) return false;
    if (std::memcmp(base + e->src, base + Slot(*e, e->cur), e->size) != 0) Show(base, *e, (e->cur + 1u) % kSlots);
    else if (fetch != Shown(*e)) guards::WriteBe32(base, e->vb + kFetchOff, Shown(*e));
    return true;
  }

  // `src` is where the stage code writes the buffer. False: no room, or the header points at a lost slot; the buffer is
  // then drawn the old way.
  bool Add(uint8_t* base, uint32_t vb, uint32_t src, uint32_t size) {
    const uint32_t fetch = guards::ReadBe32(base, vb + kFetchOff);
    if (arena_ == 0u || src == 0u || size == 0u || size > arena_size_ || InArena(fetch)) return false;
    const uint32_t step = (size + kPage - 1u) & ~(kPage - 1u);
    Entry* e = Find(vb);
    if (e == nullptr || step > e->step) {
      if (step > (arena_size_ - used_) / kSlots) return false;
      if (e == nullptr) e = &entries_.emplace_back();
      e->slots = arena_ + used_;
      e->step = step;
      used_ += step * kSlots;
    }
    e->vb = vb;
    e->fetch = fetch;
    e->src = src;
    e->size = size;
    Show(base, *e, (e->cur + 1u) % kSlots);
    return true;
  }

  // Before a stage load: every header that still points at one of its slots gets its own address back, and all slots are free.
  template <typename MappedFn>
  void Restore(uint8_t* base, MappedFn mapped) {
    for (const Entry& e : entries_) {
      if (mapped(e.vb, 0x14u) && OwnsFetch(e, guards::ReadBe32(base, e.vb + kFetchOff))) {
        guards::WriteBe32(base, e.vb + kFetchOff, e.fetch);
      }
    }
    entries_.clear();
    used_ = 0u;
  }

 private:
  struct Entry {
    uint32_t vb = 0u, fetch = 0u, src = 0u, size = 0u;
    uint32_t slots = 0u, step = 0u, cur = 0u;
  };
  static uint32_t Slot(const Entry& e, uint32_t i) { return e.slots + i * e.step; }
  static uint32_t SlotFetch(const Entry& e, uint32_t i) { return Slot(e, i) | (e.fetch & 3u); }
  static uint32_t Shown(const Entry& e) { return SlotFetch(e, e.cur); }
  static bool OwnsFetch(const Entry& e, uint32_t fetch) {
    for (uint32_t i = 0; i < kSlots; ++i) {
      if (fetch == SlotFetch(e, i)) return true;
    }
    return false;
  }
  bool InArena(uint32_t fetch) const { return arena_ != 0u && fetch >= arena_ && fetch - arena_ < arena_size_; }
  const Entry* Find(uint32_t vb) const {
    for (const Entry& e : entries_) {
      if (e.vb == vb) return &e;
    }
    return nullptr;
  }
  Entry* Find(uint32_t vb) { return const_cast<Entry*>(static_cast<const VbufRing*>(this)->Find(vb)); }
  static void Show(uint8_t* base, Entry& e, uint32_t slot) {
    e.cur = slot;
    DOA4_RB_ANNOUNCE(base + Slot(e, slot), e.size);
    std::memcpy(base + Slot(e, slot), base + e.src, e.size);
    guards::WriteBe32(base, e.vb + kFetchOff, Shown(e));
  }

  uint32_t arena_ = 0u, arena_size_ = 0u, used_ = 0u;
  std::vector<Entry> entries_;
};

}  // namespace doa4::doa2u_stages
