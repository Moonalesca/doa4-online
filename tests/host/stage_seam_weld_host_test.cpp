// Host unit test for src/doa4_stage_seam_weld.{h,cpp} (mirrored X=0 HEND3N normal seam weld).
// Pure C++ (no SDK). Runs synthetic tests plus optional read-only verification on retail stg.afs stages.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "../../src/doa4_stage_seam_weld.h"

namespace {

using namespace doa4::stage_seam_weld;

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)

void PutBe16(std::vector<uint8_t>& out, uint16_t v) {
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
}

void PutBe32(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
}

void PutBeF32(std::vector<uint8_t>& out, float f) {
  uint32_t bits = 0;
  std::memcpy(&bits, &f, sizeof(bits));
  PutBe32(out, bits);
}

uint32_t ReadBe32At(const std::vector<uint8_t>& b, size_t off) {
  return (static_cast<uint32_t>(b[off]) << 24) | (static_cast<uint32_t>(b[off + 1]) << 16) |
         (static_cast<uint32_t>(b[off + 2]) << 8) | static_cast<uint32_t>(b[off + 3]);
}

uint32_t ReadLe32At(const uint8_t* p) {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

void Pad16(std::vector<uint8_t>& b) {
  while (b.size() % 16u != 0u) b.push_back(0u);
}

std::vector<uint8_t> MakeChunkHead(const char* magic, uint32_t size, uint32_t n, uint32_t toff, uint32_t xoff) {
  std::vector<uint8_t> h;
  for (size_t i = 0; i < 8u; ++i) {
    h.push_back(i < std::strlen(magic) ? static_cast<uint8_t>(magic[i]) : 0u);
  }
  PutBe32(h, 0xFF000100u);
  PutBe32(h, 0x30u);
  PutBe32(h, size);
  PutBe32(h, n);
  PutBe32(h, n);
  PutBe32(h, 0u);
  PutBe32(h, toff);
  PutBe32(h, 0u);
  PutBe32(h, xoff);
  PutBe32(h, 0u);
  return h;
}

struct TestVert {
  float px, py, pz;
  float nx, ny, nz;
  uint32_t uv_h2;
};

struct SyntheticXpr2 {
  std::vector<uint8_t> bytes;
  size_t vb_file_off = 0;
  uint32_t stride = 20u;
};

SyntheticXpr2 BuildSyntheticXpr2(const std::vector<TestVert>& verts) {
  // Build Decl (POS F3 @ 0, NRM HEND3N @ 12, TEX0 H2 @ 16, end sentinel).
  std::vector<uint8_t> elems;
  auto add_elem = [&](uint16_t stream, uint16_t off, uint32_t typ, uint8_t usage) {
    PutBe16(elems, stream);
    PutBe16(elems, off);
    PutBe32(elems, typ);
    elems.push_back(0u);
    elems.push_back(usage);
    elems.push_back(0u);
    elems.push_back(0u);
  };
  add_elem(0u, 0u, 0x2A23B9u, 0u);   // POS F3
  add_elem(0u, 12u, 0x2A2190u, 3u);  // NRM HEND3N
  add_elem(0u, 16u, 0x2C235Fu, 5u);  // TEX0 H2
  add_elem(0xFFu, 0u, 0u, 0u);       // END
  Pad16(elems);

  std::vector<uint8_t> decl;
  const uint32_t tails_off = static_cast<uint32_t>(0x30u + elems.size());
  PutBe32(decl, tails_off);  // head[0]
  PutBe32(decl, 1u);         // head[1] = num_tails
  PutBe32(decl, 0u);
  PutBe32(decl, 0u);
  PutBe32(decl, 4u);         // head[4] = num_elems
  for (int i = 5; i < 12; ++i) PutBe32(decl, 0u);
  decl.insert(decl.end(), elems.begin(), elems.end());
  // Tail 0: vb_idx=0, stride=20, 0, 0.
  PutBe32(decl, 0u);
  PutBe32(decl, 20u);
  PutBe32(decl, 0u);
  PutBe32(decl, 0u);

  // GeoDecl chunk with 1 decl at offset 0x40.
  const uint32_t gd_size = static_cast<uint32_t>(0x40u + decl.size());
  std::vector<uint8_t> gd = MakeChunkHead("GeoDecl", gd_size, 1u, 0x30u, 0u);
  PutBe32(gd, 0x40u);
  Pad16(gd);
  gd.insert(gd.end(), decl.begin(), decl.end());

  // ObjGeo chunk with pre (16 bytes) + GeoDecl at 0x40.
  const uint32_t obj_size = static_cast<uint32_t>(0x40u + gd.size());
  std::vector<uint8_t> obj = MakeChunkHead("ObjGeo", obj_size, 0u, 0x40u, 0x40u);
  for (int i = 0; i < 16; ++i) obj.push_back(0u);
  obj.insert(obj.end(), gd.begin(), gd.end());

  // MdlGeo chunk with 1 ObjGeo at offset 0x40.
  const uint32_t mg_size = static_cast<uint32_t>(0x40u + obj.size());
  std::vector<uint8_t> mg = MakeChunkHead("MdlGeo", mg_size, 1u, 0x30u, 0u);
  PutBe32(mg, 0x40u);
  Pad16(mg);
  mg.insert(mg.end(), obj.begin(), obj.end());

  // Data section: vertex buffer at offset 0.
  std::vector<uint8_t> data;
  for (const auto& v : verts) {
    PutBeF32(data, v.px);
    PutBeF32(data, v.py);
    PutBeF32(data, v.pz);
    PutBe32(data, EncodeHend3n(v.nx, v.ny, v.nz));
    PutBe32(data, v.uv_h2);
  }
  const uint32_t vb_bytes = static_cast<uint32_t>(data.size());

  // VBUF descriptor (24 bytes; last 8 bytes = fetch constant (base|3, size|3)).
  std::vector<uint8_t> vbuf_desc(16u, 0u);
  PutBe32(vbuf_desc, 0u | 3u);
  PutBe32(vbuf_desc, vb_bytes | 3u);

  // Assemble XPR2 with 2 resources: USER (MdlGeo) and VBUF.
  const uint32_t r0_off = 16u + 32u - 12u;  // relative to byte 12
  const uint32_t r1_off = r0_off + static_cast<uint32_t>(mg.size());
  const uint32_t hs = ((12u + r1_off + static_cast<uint32_t>(vbuf_desc.size()) + 0xFFFu) & ~0xFFFu) - 12u;

  SyntheticXpr2 out;
  out.bytes.resize(12u + hs, 0u);
  std::memcpy(out.bytes.data(), "XPR2", 4u);
  auto put32_at = [&](size_t pos, uint32_t v) {
    out.bytes[pos] = static_cast<uint8_t>((v >> 24) & 0xFFu);
    out.bytes[pos + 1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
    out.bytes[pos + 2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
    out.bytes[pos + 3] = static_cast<uint8_t>(v & 0xFFu);
  };
  put32_at(4u, hs);
  put32_at(8u, vb_bytes);
  put32_at(12u, 2u);

  // Rec 0: USER
  std::memcpy(out.bytes.data() + 16u, "USER", 4u);
  put32_at(20u, r0_off);
  put32_at(24u, static_cast<uint32_t>(mg.size()));
  put32_at(28u, r0_off);
  std::memcpy(out.bytes.data() + 12u + r0_off, mg.data(), mg.size());

  // Rec 1: VBUF
  std::memcpy(out.bytes.data() + 32u, "VBUF", 4u);
  put32_at(36u, r1_off);
  put32_at(40u, static_cast<uint32_t>(vbuf_desc.size()));
  put32_at(44u, r0_off);
  std::memcpy(out.bytes.data() + 12u + r1_off, vbuf_desc.data(), vbuf_desc.size());

  out.vb_file_off = out.bytes.size();
  out.bytes.insert(out.bytes.end(), data.begin(), data.end());
  return out;
}

void TestHend3nCodec() {
  const Vec3 samples[] = {
      {0.0f, 1.0f, 0.0f},
      {0.0f, -1.0f, 0.0f},
      {1.0f, 0.0f, 0.0f},
      {-1.0f, 0.0f, 0.0f},
      {0.0f, 0.0f, 1.0f},
      {0.0f, 0.0f, -1.0f},
      {0.90f, 0.43f, 0.03f},
      {-0.90f, 0.43f, 0.03f},
      {0.69f, -0.71f, 0.09f},
      {0.0f, 0.997f, 0.070f},
  };
  for (const auto& s : samples) {
    const uint32_t enc = EncodeHend3n(s.x, s.y, s.z);
    const Vec3 dec = DecodeHend3n(enc);
    CHECK(std::fabs(dec.x - s.x) < 0.002f);
    CHECK(std::fabs(dec.y - s.y) < 0.002f);
    CHECK(std::fabs(dec.z - s.z) < 0.003f);
  }
  // Exact zero X stays exact zero.
  const Vec3 z = DecodeHend3n(EncodeHend3n(0.0f, 0.6f, -0.8f));
  CHECK(z.x == 0.0f);
}

void TestSyntheticWeldAndGuards() {
  std::vector<TestVert> verts = {
      // 0, 1: Giraffe-like mirrored seam at X=0 (back of neck, 128 deg crease) -> MUST WELD.
      {0.0f, 0.188f, 0.256f, +0.90f, +0.43f, +0.03f, 0x38003C00u},
      {-0.0f, 0.188f, 0.256f, -0.90f, +0.43f, +0.03f, 0x38003C00u},
      // 2, 3: Thin double-sided sheet (wildebeest mane, |n_a + n_b| = 0 < 0.4) -> MUST NOT WELD.
      {0.0f, 0.500f, 0.100f, +0.99f, +0.05f, +0.00f, 0x38003C00u},
      {0.0f, 0.500f, 0.100f, -0.99f, +0.05f, +0.00f, 0x38003C00u},
      // 4, 5: Different UVs at same X=0 position -> MUST NOT WELD.
      {0.0f, 0.800f, 0.200f, +0.70f, +0.70f, +0.00f, 0x38003C00u},
      {0.0f, 0.800f, 0.200f, -0.70f, +0.70f, +0.00f, 0x3C003C00u},
      // 6, 7: Off-centerline (|px| >= 0.005) -> MUST NOT WELD.
      {0.05f, 0.188f, 0.256f, +0.90f, +0.43f, +0.03f, 0x38003C00u},
      {0.05f, 0.188f, 0.256f, -0.90f, +0.43f, +0.03f, 0x38003C00u},
      // 8, 9, 10, 11: 4-vertex duplicated seam group (2 +X, 2 -X) -> ALL 4 MUST WELD.
      {0.0001f, -0.224f, 0.256f, +0.69f, -0.71f, +0.09f, 0x34003800u},
      {-0.0001f, -0.224f, 0.256f, -0.69f, -0.71f, +0.09f, 0x34003800u},
      {0.0002f, -0.224f, 0.256f, +0.68f, -0.72f, +0.09f, 0x34003800u},
      {-0.0002f, -0.224f, 0.256f, -0.68f, -0.72f, +0.09f, 0x34003800u},
  };

  SyntheticXpr2 xpr = BuildSyntheticXpr2(verts);
  auto nrm_of = [&](size_t vi) {
    return DecodeHend3n(ReadBe32At(xpr.bytes, xpr.vb_file_off + vi * xpr.stride + 12u));
  };
  const uint32_t orig_thin0 = ReadBe32At(xpr.bytes, xpr.vb_file_off + 2u * xpr.stride + 12u);
  const uint32_t orig_thin1 = ReadBe32At(xpr.bytes, xpr.vb_file_off + 3u * xpr.stride + 12u);
  const uint32_t orig_uv0 = ReadBe32At(xpr.bytes, xpr.vb_file_off + 4u * xpr.stride + 12u);
  const uint32_t orig_uv1 = ReadBe32At(xpr.bytes, xpr.vb_file_off + 5u * xpr.stride + 12u);
  const uint32_t orig_off0 = ReadBe32At(xpr.bytes, xpr.vb_file_off + 6u * xpr.stride + 12u);
  const uint32_t orig_off1 = ReadBe32At(xpr.bytes, xpr.vb_file_off + 7u * xpr.stride + 12u);

  const WeldStats s1 = WeldStageXpr2InPlace(xpr.bytes.data(), xpr.bytes.size());
  CHECK(s1.vbufs_scanned == 1u);
  CHECK(s1.vbufs_welded == 1u);
  CHECK(s1.groups_welded == 2u);
  CHECK(s1.vertices_welded == 6u);

  // Pair 0,1 welded to (0, ~+0.998, ~+0.070), bit-identical.
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 0u * xpr.stride + 12u) ==
        ReadBe32At(xpr.bytes, xpr.vb_file_off + 1u * xpr.stride + 12u));
  const Vec3 w0 = nrm_of(0u);
  CHECK(w0.x == 0.0f);
  CHECK(w0.y > 0.99f);
  CHECK(w0.z > 0.05f && w0.z < 0.09f);

  // Thin sheet, UV split, and off-centerline untouched bit-for-bit.
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 2u * xpr.stride + 12u) == orig_thin0);
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 3u * xpr.stride + 12u) == orig_thin1);
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 4u * xpr.stride + 12u) == orig_uv0);
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 5u * xpr.stride + 12u) == orig_uv1);
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 6u * xpr.stride + 12u) == orig_off0);
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 7u * xpr.stride + 12u) == orig_off1);

  // 4-vert cluster all bit-identical with x == 0, y < -0.98, z > 0.10.
  const uint32_t w8_bits = ReadBe32At(xpr.bytes, xpr.vb_file_off + 8u * xpr.stride + 12u);
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 9u * xpr.stride + 12u) == w8_bits);
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 10u * xpr.stride + 12u) == w8_bits);
  CHECK(ReadBe32At(xpr.bytes, xpr.vb_file_off + 11u * xpr.stride + 12u) == w8_bits);
  const Vec3 w8 = nrm_of(8u);
  CHECK(w8.x == 0.0f);
  CHECK(w8.y < -0.98f);
  CHECK(w8.z > 0.10f && w8.z < 0.16f);

  // Idempotent on second pass.
  const WeldStats s2 = WeldStageXpr2InPlace(xpr.bytes.data(), xpr.bytes.size());
  CHECK(s2.vbufs_scanned == 1u);
  CHECK(s2.vbufs_welded == 0u);
  CHECK(s2.groups_welded == 0u);
  CHECK(s2.vertices_welded == 0u);
}

void TestMalformedInputsSafe() {
  CHECK(WeldStageXpr2InPlace(nullptr, 0u).vertices_welded == 0u);
  std::vector<uint8_t> junk = {'B', 'A', 'D', '!', 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1};
  CHECK(WeldStageXpr2InPlace(junk.data(), junk.size()).vertices_welded == 0u);

  SyntheticXpr2 xpr = BuildSyntheticXpr2({
      {0.0f, 0.1f, 0.2f, +0.8f, +0.6f, 0.0f, 0x38003800u},
      {0.0f, 0.1f, 0.2f, -0.8f, +0.6f, 0.0f, 0x38003800u},
  });
  // Truncate to every prefix below full size: must never crash or weld.
  for (size_t cut : {size_t(0), size_t(4), size_t(15), size_t(16), size_t(64), xpr.vb_file_off + 4u}) {
    std::vector<uint8_t> trunc(xpr.bytes.begin(), xpr.bytes.begin() + std::min(cut, xpr.bytes.size()));
    const WeldStats s = WeldStageXpr2InPlace(trunc.data(), trunc.size());
    CHECK(s.vertices_welded == 0u);
  }
}

void TestRetailStagesIfPresent() {
  const char* afs_path = "C:\\Users\\fsop1\\doa4\\xex\\DOA4\\stg.afs";
  std::ifstream f(afs_path, std::ios::binary);
  if (!f) {
    std::printf("NOTE: %s not present, skipping retail stage verification\n", afs_path);
    return;
  }

  uint8_t hdr[8]{};
  f.read(reinterpret_cast<char*>(hdr), 8);
  CHECK(std::memcmp(hdr, "AFS\0", 4) == 0);
  const uint32_t count = ReadLe32At(hdr + 4);
  CHECK(count > 0u && count < 4096u);

  std::vector<uint8_t> toc_raw((count + 1u) * 8u);
  f.read(reinterpret_cast<char*>(toc_raw.data()), static_cast<std::streamsize>(toc_raw.size()));
  const uint32_t foff = ReadLe32At(toc_raw.data() + count * 8u);

  f.seekg(foff, std::ios::beg);
  std::vector<std::string> names(count);
  for (uint32_t i = 0; i < count; ++i) {
    char rec[48]{};
    f.read(rec, 48);
    rec[32] = '\0';
    names[i] = rec;
  }

  auto load_and_verify = [&](const char* stage_name, uint32_t min_groups, uint32_t min_verts) {
    for (uint32_t i = 0; i < count; ++i) {
      if (names[i] != stage_name) continue;
      const uint32_t off = ReadLe32At(toc_raw.data() + i * 8u);
      const uint32_t sz = ReadLe32At(toc_raw.data() + i * 8u + 4u);
      std::vector<uint8_t> buf(sz);
      f.seekg(off, std::ios::beg);
      f.read(reinterpret_cast<char*>(buf.data()), static_cast<std::streamsize>(sz));
      CHECK(f.good());

      const WeldStats s1 = WeldStageXpr2InPlace(buf.data(), buf.size());
      std::printf("  retail %-14s: scanned=%u vbufs_welded=%u groups=%u verts=%u\n",
                  stage_name, s1.vbufs_scanned, s1.vbufs_welded, s1.groups_welded, s1.vertices_welded);
      CHECK(s1.groups_welded >= min_groups);
      CHECK(s1.vertices_welded >= min_verts);

      // Idempotent second pass must weld 0 vertices.
      const WeldStats s2 = WeldStageXpr2InPlace(buf.data(), buf.size());
      CHECK(s2.vertices_welded == 0u);
      CHECK(s2.groups_welded == 0u);
      return;
    }
    CHECK(false && "expected stage missing from stg.afs");
  };

  load_and_verify("stage_SAF.tp", 220u, 500u);
  load_and_verify("stage_DS.tpr", 65u, 130u);
  load_and_verify("stage_HEL.tp", 90u, 180u);
  load_and_verify("stage_TC.tpr", 150u, 300u);
}

}  // namespace

int main() {
  TestHend3nCodec();
  TestSyntheticWeldAndGuards();
  TestMalformedInputsSafe();
  TestRetailStagesIfPresent();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
