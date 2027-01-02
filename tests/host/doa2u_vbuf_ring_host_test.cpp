// Host test for the copies of the DOA2U stages' moving models (src/doa4_doa2u_vbuf_ring.h).
#include "../../src/doa4_doa2u_vbuf_ring.h"

#include <cstdio>
#include <deque>

using doa4::doa2u_stages::VbufRing;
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
constexpr uint32_t kArena = 0x100000u, kArenaSize = 0x40000u;
constexpr uint32_t kVb = 0x1000u, kSrc = 0x10000u, kSize = 3720u;  // a dolphin
constexpr uint32_t kFetch = kSrc | 3u;

struct World {
  std::vector<uint8_t> mem = std::vector<uint8_t>(0x200000u);
  uint8_t* base = mem.data();
  VbufRing ring;
  World() { ring.SetArena(kArena, kArenaSize); }
  void Load(uint32_t vb, uint32_t src) { g::WriteBe32(base, vb + 0x0Cu, src | 3u); }
  void Pose(uint32_t src, uint32_t size, uint8_t v) { std::memset(base + src, v, size); }
  // What a draw recorded now will read later.
  uint32_t Draw(uint32_t vb, uint32_t src, uint32_t size) {
    if (!ring.Publish(base, vb)) ring.Add(base, vb, src, size);
    return g::ReadBe32(base, vb + 0x0Cu);
  }
  // The pose at an address if it is one whole pose, else -1.
  int Read(uint32_t fetch, uint32_t size) const {
    const uint8_t* p = base + (fetch & ~3u);
    for (uint32_t i = 1; i < size; ++i) {
      if (p[i] != p[0]) return -1;
    }
    return p[0];
  }
};

bool Mapped(uint32_t, uint32_t) { return true; }

// The fault itself: the GPU thread reads the left and the right half of frame N up to `lag` frames later, when the stage
// code has already written newer poses.
void EveryDrawKeepsItsPose() {
  World w;
  w.Load(kVb, kSrc);
  for (int lag = 0; lag <= 2; ++lag) {
    std::deque<std::pair<uint32_t, int>> drawn;
    for (int f = 0; f < 200; ++f) {
      const int pose = f % 251;
      w.Pose(kSrc, kSize, uint8_t(pose));
      // The write for this frame has begun; frames still waiting are read now.
      for (const auto& [fetch, want] : drawn) CHECK(w.Read(fetch, kSize) == want);
      drawn.emplace_back(w.Draw(kVb, kSrc, kSize), pose);
      for (const auto& [fetch, want] : drawn) CHECK(w.Read(fetch, kSize) == want);
      if (drawn.size() > size_t(lag) + 1u) drawn.pop_front();
    }
  }
}

void DrawnTwiceOrPausedStaysPut() {
  World w;
  w.Load(kVb, kSrc);
  w.Pose(kSrc, kSize, 7);
  const uint32_t a = w.Draw(kVb, kSrc, kSize);
  CHECK((a & 3u) == 3u);
  CHECK((a & ~3u) >= kArena && (a & ~3u) + kSize <= kArena + kArenaSize);
  CHECK(((a & ~3u) & (VbufRing::kPage - 1u)) == 0u);
  for (int i = 0; i < 10; ++i) CHECK(w.Draw(kVb, kSrc, kSize) == a);
  w.base[kSrc + kSize - 1u] ^= 1u;  // the last byte counts too
  CHECK(w.Draw(kVb, kSrc, kSize) != a);
}

void BindsToTheStagesOwnBuffer() {
  World w;
  w.Load(kVb, kSrc);
  CHECK(w.ring.SourceFetch(kVb, kFetch) == kFetch);
  const uint32_t a = w.Draw(kVb, kSrc, kSize);
  CHECK(w.ring.SourceFetch(kVb, a) == kFetch);
  CHECK(w.ring.SourceFetch(kVb + 0x100u, a) == 0u);  // another buffer's slot
  w.Pose(kSrc, kSize, 9);
  w.Draw(kVb, kSrc, kSize);
  CHECK(w.ring.SourceFetch(kVb, a) == 0u);  // no longer the one shown
}

void StageLoads() {
  World w;
  w.Load(kVb, kSrc);
  w.Draw(kVb, kSrc, kSize);
  // Loaded again over itself: the header has its own address back, the model may have moved.
  const uint32_t src2 = kSrc + 0x8000u;
  w.Load(kVb, src2);
  w.Pose(src2, kSize, 42);
  CHECK(!w.ring.Publish(w.base, kVb));
  const uint32_t used = w.ring.UsedBytes();
  const uint32_t b = w.Draw(kVb, src2, kSize);
  CHECK(w.Read(b, kSize) == 42);
  CHECK(w.ring.UsedBytes() == used);  // same slots again
  CHECK(w.ring.SourceFetch(kVb, b) == (src2 | 3u));
  // A larger model at the same header gets larger slots.
  w.Load(kVb, src2);
  w.Pose(src2, kSize * 2u, 43);
  const uint32_t big = w.Draw(kVb, src2, kSize * 2u);
  CHECK(w.Read(big, kSize * 2u) == 43);
  for (uint8_t v = 44; v < 47; ++v) {
    w.Pose(src2, kSize * 2u, v);
    w.Draw(kVb, src2, kSize * 2u);
  }
  CHECK(w.Read(big, kSize * 2u) == 43);  // slots do not overlap
  // Restore gives back what still points at a slot and leaves alone what the game changed since.
  const uint32_t vb2 = kVb + 0x100u;
  w.Load(vb2, kSrc);
  w.Draw(vb2, kSrc, kSize);
  g::WriteBe32(w.base, vb2 + 0x0Cu, 0x12345678u);
  w.ring.Restore(w.base, Mapped);
  CHECK(g::ReadBe32(w.base, kVb + 0x0Cu) == (src2 | 3u));
  CHECK(g::ReadBe32(w.base, vb2 + 0x0Cu) == 0x12345678u);
  CHECK(w.ring.Empty() && w.ring.UsedBytes() == 0u);
  // Unmapped headers are not touched.
  w.Load(kVb, kSrc);
  const uint32_t c = w.Draw(kVb, kSrc, kSize);
  w.ring.Restore(w.base, [](uint32_t, uint32_t) { return false; });
  CHECK(g::ReadBe32(w.base, kVb + 0x0Cu) == c);
  // That header now points at a slot nobody owns: never taken for a stage's own buffer.
  CHECK(w.ring.SourceFetch(kVb, c) == 0u);
  CHECK(!w.ring.Publish(w.base, kVb) && !w.ring.Add(w.base, kVb, kSrc, kSize));
}

void RunsOutOfRoom() {
  World w;
  const uint32_t big = 0x8000u;  // two of these fill the arena
  std::vector<uint32_t> seen;
  for (uint32_t i = 0; i < 3u; ++i) {
    const uint32_t vb = kVb + i * 0x100u, src = kSrc + i * big;
    w.Load(vb, src);
    w.Pose(src, big, uint8_t(i + 1u));
    seen.push_back(w.Draw(vb, src, big));
  }
  CHECK(w.Read(seen[0], big) == 1 && w.Read(seen[1], big) == 2);
  CHECK(seen[2] == ((kSrc + 2u * big) | 3u));  // drawn the old way
  CHECK(w.ring.UsedBytes() == kArenaSize);
  VbufRing none;  // no guest memory at all
  CHECK(!none.HasArena() && !none.Add(w.base, kVb + 0x200u, kSrc, kSize));
  CHECK(none.SourceFetch(kVb, kFetch) == kFetch);
}

void ModelsDoNotShareSlots() {
  World w;
  for (uint32_t i = 0; i < 4u; ++i) w.Load(kVb + i * 0x100u, kSrc + i * 0x2000u);
  for (int f = 0; f < 20; ++f) {
    uint32_t at[4];
    for (uint32_t i = 0; i < 4u; ++i) {
      w.Pose(kSrc + i * 0x2000u, kSize + i, uint8_t(f * 4 + int(i)));
      at[i] = w.Draw(kVb + i * 0x100u, kSrc + i * 0x2000u, kSize + i);
    }
    for (uint32_t i = 0; i < 4u; ++i) CHECK(w.Read(at[i], kSize + i) == f * 4 + int(i));
  }
}

// Rollback rewinds guest memory (vb + 0x0C) back to an older ring slot while host Entry::cur stays ahead.
// The next live draw must keep publishing new poses (without overwriting the in-flight slot), heal the header
// even when the pose matches the host's current slot, and Restore must still hand back the stage's own address.
void RollbackRewindDoesNotFreezeOrLeakHeader() {
  // 1. Rewind 1..3 frames and continue animating: must never freeze or clobber in-flight GPU slots.
  for (uint32_t rewind_depth = 1u; rewind_depth <= 3u; ++rewind_depth) {
    World w;
    w.Load(kVb, kSrc);
    std::vector<uint32_t> history;
    for (uint8_t pose = 1u; pose <= 5u; ++pose) {
      w.Pose(kSrc, kSize, pose);
      history.push_back(w.Draw(kVb, kSrc, kSize));
    }
    const uint32_t in_flight = history.back();            // pose 5 (host Entry::cur)
    const uint32_t rewound = history[history.size() - 1u - rewind_depth];  // older slot restored by rollback
    g::WriteBe32(w.base, kVb + 0x0Cu, rewound);

    // Next live frame writes a new pose (pose 6): Publish must succeed, show pose 6, and preserve the last kSlots - 1
    // in-flight GPU slots (poses 3, 4, 5). Note: for rewind_depth == 3, (cur + 1) % 4 legitimately wraps to rewound.
    w.Pose(kSrc, kSize, 6u);
    CHECK(w.ring.Publish(w.base, kVb));
    const uint32_t after = g::ReadBe32(w.base, kVb + 0x0Cu);
    CHECK(after != in_flight);
    CHECK(w.Read(after, kSize) == 6);
    CHECK(w.Read(history[4], kSize) == 5);
    CHECK(w.Read(history[3], kSize) == 4);
    CHECK(w.Read(history[2], kSize) == 3);
    CHECK(w.ring.SourceFetch(kVb, after) == kFetch);

    // Subsequent poses keep advancing normally.
    w.Pose(kSrc, kSize, 7u);
    const uint32_t next = w.Draw(kVb, kSrc, kSize);
    CHECK(w.Read(next, kSize) == 7);
    CHECK(w.Read(after, kSize) == 6);
  }

  // 2. Rewind when src already matches host's current slot: Publish must still update vb + 0x0C off the stale slot.
  {
    World w;
    w.Load(kVb, kSrc);
    w.Pose(kSrc, kSize, 10u);
    const uint32_t slot_old = w.Draw(kVb, kSrc, kSize);
    w.Pose(kSrc, kSize, 20u);
    const uint32_t slot_cur = w.Draw(kVb, kSrc, kSize);
    CHECK(slot_old != slot_cur);
    // Rollback rewinds vb + 0x0C to slot_old while src holds pose 20 (same bytes as slot_cur).
    g::WriteBe32(w.base, kVb + 0x0Cu, slot_old);
    CHECK(w.ring.Publish(w.base, kVb));
    const uint32_t shown = g::ReadBe32(w.base, kVb + 0x0Cu);
    CHECK(shown == slot_cur);
    CHECK(w.Read(shown, kSize) == 20);
  }

  // 3. Stage teardown (Restore) immediately after rollback before any live draw must still restore e.fetch.
  {
    World w;
    w.Load(kVb, kSrc);
    w.Pose(kSrc, kSize, 1u);
    const uint32_t slot_old = w.Draw(kVb, kSrc, kSize);
    w.Pose(kSrc, kSize, 2u);
    w.Draw(kVb, kSrc, kSize);
    g::WriteBe32(w.base, kVb + 0x0Cu, slot_old);
    w.ring.Restore(w.base, Mapped);
    CHECK(g::ReadBe32(w.base, kVb + 0x0Cu) == kFetch);
    CHECK(w.ring.Empty() && w.ring.UsedBytes() == 0u);
  }

  // 4. Foreign arena slot belonging to another buffer must still be rejected by Publish and left alone by Restore.
  {
    World w;
    const uint32_t vb2 = kVb + 0x100u, src2 = kSrc + 0x2000u;
    w.Load(kVb, kSrc);
    w.Load(vb2, src2);
    w.Pose(kSrc, kSize, 1u);
    w.Pose(src2, kSize, 2u);
    w.Draw(kVb, kSrc, kSize);
    const uint32_t foreign = w.Draw(vb2, src2, kSize);
    g::WriteBe32(w.base, kVb + 0x0Cu, foreign);
    CHECK(!w.ring.Publish(w.base, kVb));
    w.ring.Restore(w.base, Mapped);
    CHECK(g::ReadBe32(w.base, kVb + 0x0Cu) == foreign);
    CHECK(g::ReadBe32(w.base, vb2 + 0x0Cu) == (src2 | 3u));
  }
}
}  // namespace

int main() {
  EveryDrawKeepsItsPose();
  DrawnTwiceOrPausedStaysPut();
  BindsToTheStagesOwnBuffer();
  StageLoads();
  RunsOutOfRoom();
  ModelsDoNotShareSlots();
  RollbackRewindDoesNotFreezeOrLeakHeader();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
