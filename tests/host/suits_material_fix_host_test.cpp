// Host unit test for src/doa4_suits_material_fix.h (Ayane DOAX2 vay_sk_d panty blowout fix).
// Pure C++23, no SDK dependency, runs on Windows and Linux/POSIX.

#include "../../src/doa4_suits_material_fix.h"

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <utility>
#include <vector>

namespace {

using namespace doa4::suits_material_fix;

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)

void StoreBe32(uint8_t* base, uint32_t addr, uint32_t v) {
  base[addr + 0] = static_cast<uint8_t>((v >> 24) & 0xFFu);
  base[addr + 1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  base[addr + 2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  base[addr + 3] = static_cast<uint8_t>(v & 0xFFu);
}

uint32_t LoadBe32(const uint8_t* base, uint32_t addr) {
  return (static_cast<uint32_t>(base[addr + 0]) << 24) |
         (static_cast<uint32_t>(base[addr + 1]) << 16) |
         (static_cast<uint32_t>(base[addr + 2]) << 8) |
         static_cast<uint32_t>(base[addr + 3]);
}

void StoreBeF32(uint8_t* base, uint32_t addr, float v) {
  StoreBe32(base, addr, std::bit_cast<uint32_t>(v));
}

float LoadBeF32(const uint8_t* base, uint32_t addr) {
  return std::bit_cast<float>(LoadBe32(base, addr));
}

bool Approx(float a, float b, float eps = 1e-4f) {
  return std::fabs(a - b) <= eps;
}

struct SubSpec {
  uint32_t shader = 0x34u;
  uint32_t nst = 3u;
  float amb[4] = {1.0f, 1.0f, 1.0f, 0.0f};
  float diff[4] = {0.5f, 0.5f, 0.5f, 0.0f};
  float spec[4] = {0.529f, 0.510f, 0.516f, 0.0f};
  float power = 4.839f;
  uint32_t key = kSuitMaterialSentinel;
  uint32_t mat_rel = 0x80u;
};

struct SyntheticPack {
  std::vector<uint8_t> mem;
  uint32_t resource = 0x1000u;
  std::vector<uint32_t> mat_addrs;
};

// Builds a minimal relocated XPR2 pack (matching sub_8277E158 / res_RelocateResourcePackHeader)
// inside a synthetic guest memory buffer at guest address 0x1000.
SyntheticPack BuildRelocatedPack(const std::vector<SubSpec>& subs, bool mdlgeo_at_slot0 = false,
                                 bool relocated = true) {
  SyntheticPack pack;
  pack.mem.assign(0x10000u, 0u);
  uint8_t* const base = pack.mem.data();
  const uint32_t res = pack.resource;

  // XPR2 header: magic, header_size, data_size, res_count
  StoreBe32(base, res + 0u, 0x58505232u);
  const uint32_t res_count = 3u;
  StoreBe32(base, res + 12u, res_count);

  const uint32_t user0_off = 0x100u;  // relative to res + 12
  const uint32_t user1_off = 0x200u;
  const uint32_t user2_off = 0x4000u;

  auto write_entry = [&](uint32_t idx, uint32_t tag, uint32_t off, uint32_t sz) {
    const uint32_t at = res + 16u + idx * 16u;
    StoreBe32(base, at + 0u, tag);
    StoreBe32(base, at + 4u, off);
    StoreBe32(base, at + 8u, sz);
    StoreBe32(base, at + 12u, 0u);
  };

  const uint32_t mdlgeo_off = mdlgeo_at_slot0 ? user0_off : user1_off;
  const uint32_t other_off = mdlgeo_at_slot0 ? user1_off : user0_off;
  write_entry(0u, 0x55534552u, user0_off, 0x80u);
  write_entry(1u, 0x55534552u, user1_off, 0x3C00u);
  write_entry(2u, 0x55534552u, user2_off, 0x80u);
  std::memcpy(base + res + 12u + other_off, "Hie\0\0\0\0\0", 8u);

  const uint32_t mdlgeo = res + 12u + mdlgeo_off;
  std::memcpy(base + mdlgeo, "MdlGeo\0\0", 8u);
  base[mdlgeo + 8u] = 0xFFu;
  base[mdlgeo + 9u] = relocated ? 1u : 0u;
  base[mdlgeo + 10u] = 1u;
  StoreBe32(base, mdlgeo + 20u, 1u);  // 1 ObjGeo
  const uint32_t geo_tbl = mdlgeo + 0x30u;
  const uint32_t obj0 = mdlgeo + 0x40u;
  StoreBe32(base, mdlgeo + 32u, relocated ? geo_tbl : 0x30u);
  StoreBe32(base, geo_tbl, relocated ? obj0 : 0x40u);

  std::memcpy(base + obj0, "ObjGeo\0\0", 8u);
  base[obj0 + 8u] = 0xFFu;
  base[obj0 + 9u] = relocated ? 1u : 0u;
  base[obj0 + 10u] = 1u;
  StoreBe32(base, obj0 + 20u, static_cast<uint32_t>(subs.size()));
  const uint32_t sub_tbl = obj0 + 0x40u;
  StoreBe32(base, obj0 + 32u, relocated ? sub_tbl : 0x40u);

  uint32_t cursor = sub_tbl + ((static_cast<uint32_t>(subs.size()) * 4u + 15u) & ~15u);
  for (size_t i = 0; i < subs.size(); ++i) {
    const uint32_t sub = cursor;
    cursor += 0x190u;
    StoreBe32(base, sub_tbl + static_cast<uint32_t>(i) * 4u, relocated ? sub : (sub - obj0));
    StoreBe32(base, sub + 0x18u, subs[i].nst);
    StoreBe32(base, sub + 0x20u, subs[i].mat_rel);
    StoreBe32(base, sub + 0x30u, subs[i].shader);
    if (subs[i].mat_rel != 0u) {
      const uint32_t mat = sub + subs[i].mat_rel;
      for (uint32_t c = 0; c < 4u; ++c) {
        StoreBeF32(base, mat + 0x00u + c * 4u, subs[i].amb[c]);
        StoreBeF32(base, mat + 0x10u + c * 4u, subs[i].diff[c]);
        StoreBeF32(base, mat + 0x20u + c * 4u, subs[i].spec[c]);
      }
      StoreBeF32(base, mat + 0x30u, subs[i].power);
      StoreBe32(base, mat + 0x34u, subs[i].key);
      pack.mat_addrs.push_back(mat);
    } else {
      pack.mat_addrs.push_back(0u);
    }
  }

  const uint32_t header_size = 0x5000u;
  const uint32_t data_size = 0x1000u;
  StoreBe32(base, res + 4u, header_size);
  StoreBe32(base, res + 8u, data_size);
  return pack;
}

void TestVaySkDPatchedAndIdempotent() {
  SubSpec skirt{};
  skirt.shader = 0x3Bu;
  skirt.nst = 4u;
  skirt.spec[0] = 0.020f;
  skirt.spec[1] = 0.040f;
  skirt.spec[2] = 0.079f;
  skirt.power = 8.0f;

  SubSpec button{};
  button.spec[0] = 0.813f;
  button.spec[1] = 0.787f;
  button.spec[2] = 0.723f;
  button.power = 12.903f;

  SubSpec panty_back{};
  panty_back.amb[3] = 0.25f;  // preserve w components
  SubSpec panty_front{};

  SyntheticPack pack = BuildRelocatedPack({skirt, button, panty_back, panty_front});
  std::vector<std::pair<uint32_t, uint32_t>> announced;
  const uint32_t patched = FixRelocatedXpr2InPlace(
      pack.mem.data(), pack.resource,
      [&](uint32_t addr, uint32_t sz) { announced.emplace_back(addr, sz); });

  CHECK(patched == 2u);
  CHECK(announced.size() == 2u);
  if (announced.size() == 2u) {
    CHECK(announced[0].first == pack.mat_addrs[2] && announced[0].second == 0x38u);
    CHECK(announced[1].first == pack.mat_addrs[3] && announced[1].second == 0x38u);
  }

  // Skirt and button untouched
  CHECK(Approx(LoadBeF32(pack.mem.data(), pack.mat_addrs[0] + 0x20u), 0.020f));
  CHECK(Approx(LoadBeF32(pack.mem.data(), pack.mat_addrs[1] + 0x20u), 0.813f));
  CHECK(Approx(LoadBeF32(pack.mem.data(), pack.mat_addrs[1] + 0x30u), 12.903f));

  // Both panty submeshes attenuated to matte cotton with power >= 1.0f
  for (size_t idx : {size_t{2}, size_t{3}}) {
    const uint32_t mat = pack.mat_addrs[idx];
    for (uint32_t c = 0; c < 3u; ++c) {
      CHECK(Approx(LoadBeF32(pack.mem.data(), mat + 0x00u + c * 4u), kVaySkDPantyAmbient));
      CHECK(Approx(LoadBeF32(pack.mem.data(), mat + 0x10u + c * 4u), kVaySkDPantyDiffuse));
      CHECK(Approx(LoadBeF32(pack.mem.data(), mat + 0x20u + c * 4u), kVaySkDPantySpecular));
    }
    CHECK(Approx(LoadBeF32(pack.mem.data(), mat + 0x30u), kVaySkDPantyPower));
    CHECK(LoadBeF32(pack.mem.data(), mat + 0x30u) >= 1.0f);
    CHECK(LoadBe32(pack.mem.data(), mat + 0x34u) == kSuitMaterialSentinel);
  }
  CHECK(Approx(LoadBeF32(pack.mem.data(), pack.mat_addrs[2] + 0x0Cu), 0.25f));

  // Idempotent on second pass
  const uint32_t patched_again = FixRelocatedXpr2InPlace(pack.mem.data(), pack.resource);
  CHECK(patched_again == 0u);
}

void TestLegacyPreProto4BStampsSentinel() {
  SubSpec legacy{};
  legacy.key = 0u;  // pre-proto-4b import without sentinel
  SyntheticPack pack = BuildRelocatedPack({legacy});
  const uint32_t patched = FixRelocatedXpr2InPlace(pack.mem.data(), pack.resource);
  CHECK(patched == 1u);
  CHECK(LoadBe32(pack.mem.data(), pack.mat_addrs[0] + 0x34u) == kSuitMaterialSentinel);
  CHECK(Approx(LoadBeF32(pack.mem.data(), pack.mat_addrs[0] + 0x20u), kVaySkDPantySpecular));
}

void TestMdlGeoInAnyUserSlot() {
  SubSpec panty{};
  SyntheticPack pack = BuildRelocatedPack({panty}, /*mdlgeo_at_slot0=*/true);
  const uint32_t patched = FixRelocatedXpr2InPlace(pack.mem.data(), pack.resource);
  CHECK(patched == 1u);
}

void TestNonMatchingMaterialsUntouched() {
  // 1) Retail aya03 panties
  SubSpec aya03{};
  aya03.spec[0] = 0.690f;
  aya03.spec[1] = 0.768f;
  aya03.spec[2] = 0.703f;
  aya03.power = 8.065f;
  aya03.key = 0u;

  // 2) Already-matte vle_sk_h c1 panties
  SubSpec vle{};
  vle.spec[0] = 0.030f;
  vle.spec[1] = 0.005f;
  vle.spec[2] = 0.005f;
  vle.power = 1.0f;

  // 3) Accessory sentinel key (must not be touched even if floats match)
  SubSpec acc{};
  acc.key = 0xFFACC001u;

  // 4) Wrong shader ID
  SubSpec wrong_sh{};
  wrong_sh.shader = 0x3Bu;

  // 5) Wrong stage count
  SubSpec wrong_nst{};
  wrong_nst.nst = 4u;

  // 6) Slight power mismatch
  SubSpec wrong_pow{};
  wrong_pow.power = 4.5f;

  // 7) Slight ambient mismatch
  SubSpec wrong_amb{};
  wrong_amb.amb[0] = 0.9f;

  // 8) Zero mat_rel
  SubSpec no_mat{};
  no_mat.mat_rel = 0u;

  SyntheticPack pack = BuildRelocatedPack({aya03, vle, acc, wrong_sh, wrong_nst, wrong_pow, wrong_amb, no_mat});
  const std::vector<uint8_t> before = pack.mem;
  const uint32_t patched = FixRelocatedXpr2InPlace(pack.mem.data(), pack.resource);
  CHECK(patched == 0u);
  CHECK(pack.mem == before);
}

void TestMalformedAndUnrelocatedInputsSafe() {
  // Null base / null resource
  CHECK(FixRelocatedXpr2InPlace(nullptr, 0x1000u) == 0u);
  std::vector<uint8_t> buf(0x2000u, 0u);
  CHECK(FixRelocatedXpr2InPlace(buf.data(), 0u) == 0u);

  // Bad magic
  StoreBe32(buf.data(), 0x100u, 0xDEADBEEFu);
  CHECK(FixRelocatedXpr2InPlace(buf.data(), 0x100u) == 0u);

  // Unrelocated MdlGeo (isRelocated == 0) must not be touched
  SyntheticPack unrel = BuildRelocatedPack({SubSpec{}}, false, /*relocated=*/false);
  CHECK(FixRelocatedXpr2InPlace(unrel.mem.data(), unrel.resource) == 0u);

  // Out-of-bounds geo_tbl pointer
  SyntheticPack bad_ptr = BuildRelocatedPack({SubSpec{}});
  const uint32_t mdlgeo = bad_ptr.resource + 12u + 0x200u;
  StoreBe32(bad_ptr.mem.data(), mdlgeo + 32u, 0xFFFF0000u);
  CHECK(FixRelocatedXpr2InPlace(bad_ptr.mem.data(), bad_ptr.resource) == 0u);
}

}  // namespace

int main() {
  TestVaySkDPatchedAndIdempotent();
  TestLegacyPreProto4BStampsSentinel();
  TestMdlGeoInAnyUserSlot();
  TestNonMatchingMaterialsUntouched();
  TestMalformedAndUnrelocatedInputsSafe();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
