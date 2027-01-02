// Host test for src/doa4_doa2u_stage_guards.h: data kept from one DOA2U stage load is only written back while that
// stage is still there, and dents pressed into a snow or sand floor never become its clean height.
#include "../../src/doa4_doa2u_stage_guards.h"

#include <array>
#include <cstdio>
#include <vector>

namespace gd = doa4::doa2u_stages::guards;

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(expr)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

constexpr uint32_t kMem = 0x4000u;
constexpr uint32_t kDat = 0x100u;
constexpr uint32_t kTier1Off = 0x1000u;

struct Mem {
  std::vector<uint8_t> b = std::vector<uint8_t>(kMem, 0u);
  uint8_t* p() { return b.data(); }
  bool ok(uint32_t a, uint32_t n) const { return uint64_t(a) + n <= b.size(); }
};

// One tier's block: +8 section offset, +0x14 edge count; the section holds the wall list offsets at +0xC and +0x10.
gd::WallSource PutBlock(Mem& m, uint32_t block, uint32_t sec_off, uint32_t ne, uint32_t o3, uint32_t o4) {
  gd::WriteBe32(m.p(), block + 0x08u, sec_off);
  gd::WriteBe32(m.p(), block + 0x14u, ne);
  gd::WriteBe32(m.p(), block + sec_off + 0x0Cu, o3);
  gd::WriteBe32(m.p(), block + sec_off + 0x10u, o4);
  return {kDat, block, ne, block + sec_off + o3, block + sec_off + o4};
}

void PutHeader(Mem& m, uint32_t kind) {
  gd::WriteBe32(m.p(), kDat + 0x04u, gd::kD2ucMagic);
  gd::WriteBe32(m.p(), kDat + 0x34u, kTier1Off);
  gd::WriteBe32(m.p(), kDat + 0x38u, kind);
}

void TestWallSource() {
  Mem m;
  PutHeader(m, 1u);
  const gd::WallSource upper = PutBlock(m, kDat, 0x40u, 96u, 0x200u, 0x700u);
  const gd::WallSource lower = PutBlock(m, kDat + kTier1Off, 0x40u, 133u, 0x300u, 0x900u);
  auto mapped = [&m](uint32_t a, uint32_t n) { return m.ok(a, n); };
  auto live = [&](const gd::WallSource& s) { return gd::WallSourceStillLoaded(m.p(), s, mapped); };

  CHECK(live(upper));
  CHECK(live(lower));
  CHECK(!live(gd::WallSource{}));

  // Another DOA2U stage at the same address, with every wall field left as it was: only the kind differs.
  PutHeader(m, 2u);
  CHECK(!live(upper));
  CHECK(!live(lower));
  PutHeader(m, 1u);
  CHECK(live(upper));

  // One of DOA4's own stages there (no D2UC mark).
  gd::WriteBe32(m.p(), kDat + 0x04u, 0x00000040u);
  CHECK(!live(upper));
  PutHeader(m, 1u);

  // The same kind of stage, but built differently: each field alone must refuse.
  PutBlock(m, kDat, 0x40u, 95u, 0x200u, 0x700u);
  CHECK(!live(upper));
  PutBlock(m, kDat, 0x40u, 96u, 0x204u, 0x700u);
  CHECK(!live(upper));
  PutBlock(m, kDat, 0x40u, 96u, 0x200u, 0x70Cu);
  CHECK(!live(upper));
  PutBlock(m, kDat, 0x40u, 96u, 0x200u, 0x700u);
  CHECK(live(upper));
  gd::WriteBe32(m.p(), kDat + 0x34u, kTier1Off + 0x10u);
  CHECK(!live(lower));
  CHECK(live(upper));
  PutHeader(m, 1u);

  // Memory that is gone.
  CHECK(!gd::WallSourceStillLoaded(m.p(), upper, [](uint32_t, uint32_t) { return false; }));
}

constexpr uint32_t kVb = 0x2000u;
constexpr uint32_t kN = 5u;

void PutFloor(Mem& m, float lift = 0.0f) {
  for (uint32_t i = 0; i < kN; ++i) {
    const uint32_t vo = kVb + i * 20u;
    gd::WriteBeFloat(m.p(), vo + 0u, 1.5f * float(i));
    gd::WriteBeFloat(m.p(), vo + 4u, 0.31f + 0.013f * float(i) + lift);
    gd::WriteBeFloat(m.p(), vo + 8u, -2.25f * float(i));
    gd::WriteBe32(m.p(), vo + 12u, 0x1FF00000u + i);
  }
}

std::vector<gd::FloorVert> Snapshot(Mem& m) {
  std::vector<gd::FloorVert> v;
  for (uint32_t i = 0; i < kN; ++i) {
    const uint32_t vo = kVb + i * 20u;
    v.push_back({vo, gd::ReadBeFloat(m.p(), vo), gd::ReadBeFloat(m.p(), vo + 4u), gd::ReadBeFloat(m.p(), vo + 8u), 0.0f,
                 1.0f, 0.0f, gd::ReadBe32(m.p(), vo + 12u), 0.0f});
  }
  return v;
}

void Press(Mem& m, gd::FloorVert& v, float depth) {
  v.depth = depth;
  gd::WriteBeFloat(m.p(), v.vo + 4u, v.base_y - depth);
  gd::WriteBe32(m.p(), v.vo + 12u, 0xABCDEF01u);
}

void TestFloor() {
  Mem m;
  PutFloor(m);
  const std::vector<uint8_t> clean = m.b;
  auto v = Snapshot(m);
  const auto v0 = v;
  Press(m, v[1], 0.055f);
  Press(m, v[3], 0.078f);
  const std::vector<uint8_t> pressed = m.b;

  // Taken up again in the same match: the dents stay in the picture, and the clean height is not the pressed one.
  CHECK(gd::RebindFloor(m.p(), v, false));
  CHECK(m.b == pressed);
  CHECK(v[1].depth == 0.055f && v[1].base_y == v0[1].base_y);
  CHECK(v[3].depth == 0.078f && v[3].base_y == v0[3].base_y);

  // A round reset came in between: every byte is back as it was loaded.
  CHECK(gd::RebindFloor(m.p(), v, true));
  CHECK(m.b == clean);
  CHECK(v[1].depth == 0.0f && v[3].depth == 0.0f);

  // The stage was loaded again: the buffer is clean, so the old depths must go (else new dents would not show).
  Press(m, v[1], 0.055f);
  m.b = clean;
  CHECK(gd::RebindFloor(m.p(), v, false));
  CHECK(m.b == clean);
  CHECK(v[1].depth == 0.0f);

  // Another stage's vertices at the same address: refused, and not one byte written, reset asked for or not.
  Press(m, v[1], 0.055f);
  PutFloor(m, 0.5f);
  const std::vector<uint8_t> other = m.b;
  CHECK(!gd::RebindFloor(m.p(), v, true));
  CHECK(!gd::RebindFloor(m.p(), v, false));
  CHECK(m.b == other);
  // Same heights, moved in x or z only.
  for (uint32_t off : {0u, 8u}) {
    m.b = clean;
    v = v0;
    gd::WriteBeFloat(m.p(), v[4].vo + off, 77.0f);
    CHECK(!gd::RebindFloor(m.p(), v, false));
  }
  std::vector<gd::FloorVert> none;
  CHECK(!gd::RebindFloor(m.p(), none, false));
}

void TestPick() {
  struct Chunk {
    uint32_t vb_addr = 0u, snap_vb_addr = 0u;
  };
  std::array<Chunk, 3> c{};
  CHECK(gd::PickFloorChunk(c, 0u, 0x10u) == 0u);
  c[0] = {0u, 0x10u};
  c[1] = {0u, 0x20u};
  CHECK(gd::PickFloorChunk(c, 2u, 0x20u) == 1u);  // drawn in another order than the first time
  CHECK(gd::PickFloorChunk(c, 2u, 0x30u) == 2u);  // a new buffer does not push a kept snapshot out
  c[0] = {0x10u, 0x10u};
  c[2] = {0x30u, 0x30u};
  CHECK(gd::PickFloorChunk(c, 3u, 0x40u) == 1u);  // full: one that is not bound
  c[1].vb_addr = 0x20u;
  CHECK(gd::PickFloorChunk(c, 3u, 0x40u) == 3u);
}

void TestMeshSetPrebind() {
  Mem m;
  auto mapped = [&m](uint32_t a, uint32_t n) { return m.ok(a, n); };

  // Build a GfxMeshSet (+0x14 submeshCount, +0x20 submeshes array ptr) with 3 material pointers (one null).
  constexpr uint32_t kMeshSet = 0x0400u;
  constexpr uint32_t kArr = 0x0500u;
  constexpr uint32_t kMatA = 0x0600u;
  constexpr uint32_t kMatB = 0x0800u;
  gd::WriteBe32(m.p(), kMeshSet + 0x14u, 3u);
  gd::WriteBe32(m.p(), kMeshSet + 0x20u, kArr);
  gd::WriteBe32(m.p(), kArr + 0u, kMatA);
  gd::WriteBe32(m.p(), kArr + 4u, 0u);  // null entry skipped cleanly
  gd::WriteBe32(m.p(), kArr + 8u, kMatB);

  std::vector<uint32_t> visited;
  const uint32_t n = gd::ForEachMeshSetMaterial(m.p(), kMeshSet, mapped, [&](uint32_t mat) {
    visited.push_back(mat);
  });
  CHECK(n == 2u);
  CHECK(visited.size() == 2u && visited[0] == kMatA && visited[1] == kMatB);

  // Unmapped / zero / huge count mesh sets refuse cleanly without visiting anything.
  visited.clear();
  CHECK(gd::ForEachMeshSetMaterial(m.p(), 0u, mapped, [&](uint32_t mat) { visited.push_back(mat); }) == 0u);
  CHECK(visited.empty());
  gd::WriteBe32(m.p(), kMeshSet + 0x14u, 50000u);  // exceeds safety cap
  CHECK(gd::ForEachMeshSetMaterial(m.p(), kMeshSet, mapped, [&](uint32_t mat) { visited.push_back(mat); }) == 0u);
  CHECK(visited.empty());
  gd::WriteBe32(m.p(), kMeshSet + 0x14u, 2u);
  gd::WriteBe32(m.p(), kMeshSet + 0x20u, kMem - 4u);  // array overflows guest buffer
  CHECK(gd::ForEachMeshSetMaterial(m.p(), kMeshSet, mapped, [&](uint32_t mat) { visited.push_back(mat); }) == 0u);
  CHECK(visited.empty());
  gd::WriteBe32(m.p(), kMeshSet + 0x20u, kArr);
  gd::WriteBe32(m.p(), kArr + 0u, kMem - 0x40u);  // material struct (+0xD0) overflows guest buffer -> skipped
  gd::WriteBe32(m.p(), kArr + 4u, kMatB);
  CHECK(gd::ForEachMeshSetMaterial(m.p(), kMeshSet, mapped, [&](uint32_t mat) { visited.push_back(mat); }) == 1u);
  CHECK(visited.size() == 1u && visited[0] == kMatB);

  // Template-instanced dynamic tags (raw template vertices at origin until UpdateDynamicParticles places them).
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F90005u));  // BC morph seagulls (the Island V-wing flash!)
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F90009u));  // BC coconuts
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9000Du));  // BC rubber duck body
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9000Eu));  // BC rubber duck eyes
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9000Fu));  // BC rubber duck beak
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9001Au));  // GL1 snow rabbit
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F90027u));  // SEA chains
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F90028u));  // SEA shark A
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F90029u));  // SEA shark B
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9002Au));  // SEA whale shark
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9002Bu));  // SEA jelly bell
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9002Du));  // SEA special swimmer
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9002Fu));  // SEA jelly tent
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9003Au));  // SEA shark C
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9003Cu));  // SEA caustic overlay 0
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F9003Fu));  // SEA caustic overlay 3
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F90080u));  // SEA fish species 0
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F90091u));  // SEA fish species 17
  CHECK(gd::IsTemplateInstancedDynamicTag(0xD2F90092u));  // SEA jelly arms

  // In-place deformed world-space meshes, already-parked particles, and static tags must NOT be classified as raw templates.
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2F90001u));  // snow quads (parked)
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2F90003u));  // BC water A (in-place)
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2F9000Au));  // BC palm fronds (in-place)
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2F90019u));  // GL1 snow floor (in-place)
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2F90030u));  // BC sand floor (in-place)
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2F90033u));  // BC sails (in-place)
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2F90024u));  // SEA godrays (in-place)
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2F9003Bu));  // SEA water dome (in-place)
  CHECK(!gd::IsTemplateInstancedDynamicTag(0xD2010000u));  // static stage material
}

}  // namespace

int main() {
  TestWallSource();
  TestFloor();
  TestPick();
  TestMeshSetPrebind();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
