// Host test of src/doa4_doa2u_props.cpp (DOA2U/DOA3 Story Mode virtual part-1 nunchuck sidecar extractor & wiring).
// Built by run_doa2u_props_test.bat; prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
#include "../../src/doa4_doa2u_props.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "../../src/doa4_sha256.h"
#include "../../src/doa4_suitconv_be.h"
#include "../../src/doa4_suitconv_tpr.h"

namespace {

namespace props = doa4::doa2u_props;
namespace tpr = doa4::suitconv::tpr;
namespace be = doa4::suitconv::be;
namespace co = doa4::costumes;
namespace lib = doa4::library;
namespace afs = doa4::afs;

using Bytes = std::vector<uint8_t>;

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                                                      \
  do {                                                                                   \
    ++g_checks;                                                                          \
    if (!(cond)) {                                                                       \
      ++g_failures;                                                                      \
      std::printf("FAIL line %d: %s\n", __LINE__, #cond);                                \
    }                                                                                    \
  } while (0)

constexpr uint8_t kTxHead[16] = {0, 3, 0, 1, 0, 0, 0, 0, 0xff, 0xff, 0, 0, 0xff, 0xff, 0, 0};
constexpr uint8_t kVbHead[12] = {0, 1, 0, 1, 0, 0, 0, 0, 0xff, 0xff, 0, 0};
constexpr uint8_t kIbHead[12] = {0, 2, 0, 1, 0, 0, 0, 0, 0xff, 0xff, 0, 0};

void PutU32(Bytes& out, uint32_t v) {
  out.push_back(uint8_t(v >> 24));
  out.push_back(uint8_t(v >> 16));
  out.push_back(uint8_t(v >> 8));
  out.push_back(uint8_t(v));
}

void PutLe32(Bytes& out, uint32_t v) {
  out.push_back(uint8_t(v));
  out.push_back(uint8_t(v >> 8));
  out.push_back(uint8_t(v >> 16));
  out.push_back(uint8_t(v >> 24));
}

Bytes MakeIdentityMat(float tx, float ty, float tz) {
  be::Writer w;
  const float m[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, tx, ty, tz, 1};
  for (float f : m) w.F32(f);
  return w.Take();
}

tpr::ObjGeo MakeSimpleObjGeo(uint32_t oid, uint32_t vb_idx, uint32_t ib_idx, uint32_t tex_idx,
                             uint32_t mesh_index = 0) {
  tpr::ObjGeo g;
  be::Writer pre;
  pre.U32(0x20000);
  pre.U32(oid);
  pre.U32(0);
  pre.U32(0);
  g.pre = pre.Take();

  tpr::Decl d;
  d.head.fill(0);
  d.head[2] = ib_idx;
  d.head[3] = 3;
  d.head[5] = 1;
  d.elems.push_back({0, 0, 0x2A23B9, 0, 0, 0, 0});
  d.elems.push_back({0xFF, 0, 0, 0, 0, 0, 0});
  be::Writer tail;
  tail.U32(vb_idx);
  tail.U32(12);
  tail.U32(0);
  tail.U32(0);
  d.tails.push_back(tail.Take());
  g.decls.push_back(std::move(d));

  // Mesh: 0x30 header + 1 texture stage (0x40 bytes) = 0x70 bytes (16-byte aligned).
  // Word 0 is the submesh index within the object (NOT the IBUF resource index, which lives in Decl::head[2]).
  Bytes m(0x70, 0);
  be::PackIntoU32(m, 0, mesh_index);
  be::PackIntoU32(m, 8, 0);    // decl 0
  be::PackIntoU32(m, 0x10, 0); // istart
  be::PackIntoU32(m, 0x14, 3); // icount
  be::PackIntoU32(m, 0x18, 1); // 1 texture stage
  be::PackIntoU32(m, 0x30 + 8, tex_idx);
  g.meshes.push_back(std::move(m));
  return g;
}

tpr::ObjInfo MakeSimpleObjInfo(uint32_t oid, bool with_palette = false) {
  tpr::ObjInfo inf;
  inf.words.fill(0);
  inf.words[0] = 0x10001;
  inf.words[1] = oid;
  inf.bounds.assign(0x30, 0);
  if (with_palette) inf.palette = {0, 1};
  inf.infos.push_back(Bytes(0x20, 0));
  return inf;
}

struct SyntheticDonor {
  Bytes tpr_bytes;
  Bytes cat_bytes;
  uint8_t base_oid = 0x1E;
};

// Build a synthetic donor mimicking jan00 (11 nunchuck objects at 0x1E..0x28 amidst unrelated body objects 0..0x2A,
// with extra body textures/VBs/IBs and trailing 91 20 / 91 21 body entries after a0 00 28).
SyntheticDonor BuildSyntheticDonor(bool corrupt_palette = false, bool corrupt_parent = false,
                                   bool omit_a1_07 = false) {
  SyntheticDonor out;
  constexpr uint32_t kTotalObjs = 0x2B;  // 43 objects; nunchuck at 0x1E..0x28
  constexpr uint32_t kBase = 0x1E;

  // Textures: 0=body, 1=nun_tex0, 2=body2, 3=nun_tex1.
  // VBs: 0..kTotalObjs-1 (one per object).
  // IBs: 0..kTotalObjs-1 (one per object, mirroring retail ryu00/jan00 where Decl::head[2] holds non-zero IBUF indices).
  Bytes data;
  std::vector<Bytes> tx_descs, vb_descs, ib_descs;
  for (uint32_t ti = 0; ti < 4; ++ti) {
    const uint64_t pos = tpr::Al(data.size(), 0x1000);
    data.resize(size_t(pos), 0);
    const size_t tsz = 0x1000 * (ti + 1);
    data.insert(data.end(), tsz, uint8_t(0xA0 + ti));
    Bytes desc(kTxHead, kTxHead + 16);
    for (int k = 0; k < 6; ++k) PutU32(desc, k == 1 ? uint32_t(pos | 0x123u) : 0u);
    tx_descs.push_back(std::move(desc));
  }
  for (uint32_t vi = 0; vi < kTotalObjs; ++vi) {
    const uint64_t pos = tpr::Al(data.size(), 0x1000);
    data.resize(size_t(pos), 0);
    const size_t vsz = 0x40;
    data.insert(data.end(), vsz, uint8_t(0x20 + (vi & 0x7F)));
    Bytes desc(kVbHead, kVbHead + 12);
    PutU32(desc, uint32_t(pos | 3u));
    PutU32(desc, uint32_t(vsz | 2u));
    vb_descs.push_back(std::move(desc));
  }
  for (uint32_t ii = 0; ii < kTotalObjs; ++ii) {
    const uint64_t pos = tpr::Al(data.size(), 0x1000);
    data.resize(size_t(pos), 0);
    const size_t isz = 0x20;
    data.insert(data.end(), isz, uint8_t(0xE0 + (ii & 0x1F)));
    Bytes desc(kIbHead, kIbHead + 12);
    PutU32(desc, uint32_t(pos));
    PutU32(desc, uint32_t(isz));
    ib_descs.push_back(std::move(desc));
  }
  data.resize(size_t(tpr::Al(data.size(), 0x1000)), 0);

  std::vector<tpr::ObjGeo> geos;
  std::vector<tpr::ObjInfo> infos;
  for (uint32_t oid = 0; oid < kTotalObjs; ++oid) {
    const bool is_nun = oid >= kBase && oid <= kBase + 10;
    const uint32_t tx = is_nun ? ((oid == kBase || oid == kBase + 1) ? 1u : 3u) : (oid & 1u ? 0u : 2u);
    const uint32_t mesh_idx = (is_nun && oid == kBase + 1) ? 1u : 0u;
    geos.push_back(MakeSimpleObjGeo(oid, oid, oid, tx, mesh_idx));
    infos.push_back(MakeSimpleObjInfo(oid, corrupt_palette && oid == kBase));
  }

  // Hie layout mirroring jan00:
  //   hi=0: body root (id=0, parent=-1)
  //   hi=1: nunchuck stick B root (id=kBase+1, parent=-1, children=[34, 35])
  //   hi=2: nunchuck blur root (id=kBase+10, parent=-1, children=[])
  //   hi=3..33: other body nodes
  //   hi=34: nunchuck stick A (id=kBase+0, parent=1 or 0 if corrupt_parent)
  //   hi=35..42: chain links 0..7 (id=kBase+2..kBase+9, parent=1,35,36..41)
  std::vector<tpr::Node> nodes(kTotalObjs);
  std::set<uint32_t> used_ids;
  nodes[1] = tpr::Node::FromBytes(MakeIdentityMat(0.1f, 0.2f, 0.3f), kBase + 1, -1, {34, 35});
  nodes[2] = tpr::Node::FromBytes(MakeIdentityMat(0.4f, 0.5f, 0.6f), kBase + 10, -1, {});
  nodes[34] = tpr::Node::FromBytes(MakeIdentityMat(0.0f, 0.583f, 0.0f), kBase + 0, corrupt_parent ? 0 : 1, {});
  used_ids.insert({kBase + 0, kBase + 1, kBase + 10});
  for (uint32_t c = 0; c < 8; ++c) {
    const int64_t par = (c == 0) ? 1 : int64_t(35 + c - 1);
    std::vector<int64_t> ch;
    if (c < 7) ch.push_back(int64_t(35 + c + 1));
    nodes[35 + c] = tpr::Node::FromBytes(MakeIdentityMat(0.0f, 0.0242f * float(c + 1), 0.0f), kBase + 2 + c, par, ch);
    used_ids.insert(kBase + 2 + c);
  }
  uint32_t next_body_id = 0;
  for (uint32_t hi = 0; hi < kTotalObjs; ++hi) {
    if (hi == 1 || hi == 2 || (hi >= 34 && hi <= 42)) continue;
    while (used_ids.count(next_body_id)) ++next_body_id;
    nodes[hi] = tpr::Node::FromBytes(MakeIdentityMat(0, 0, 0), next_body_id++, hi == 0 ? -1 : 0, {});
  }

  static constexpr tpr::Fourcc kUser = tpr::MakeFourcc("USER"), kTx = tpr::MakeFourcc("TX2D"),
                               kVb = tpr::MakeFourcc("VBUF"), kIb = tpr::MakeFourcc("IBUF");
  be::Writer u0;
  for (uint64_t v : {uint64_t(7), uint64_t(4), uint64_t(tx_descs.size()), uint64_t(4), uint64_t(vb_descs.size()),
                     4 + uint64_t(tx_descs.size()), uint64_t(ib_descs.size()),
                     4 + uint64_t(tx_descs.size()) + uint64_t(vb_descs.size()), uint64_t(1), uint64_t(2), uint64_t(3),
                     uint64_t(16)}) {
    u0.U32(v);
  }
  tpr::Xpr x;
  x.res.push_back({kUser, u0.Take()});
  x.res.push_back({kUser, tpr::BuildMdlGeo(geos)});
  x.res.push_back({kUser, tpr::BuildMdlInfo(infos)});
  x.res.push_back({kUser, tpr::BuildHie(nodes)});
  for (auto& d : tx_descs) x.res.push_back({kTx, std::move(d)});
  for (auto& d : vb_descs) x.res.push_back({kVb, std::move(d)});
  for (auto& d : ib_descs) x.res.push_back({kIb, std::move(d)});
  x.data = std::move(data);
  out.tpr_bytes = x.Build(1);

  // Build matching CAT with main body entries + state 60 20 + state 60 21 (+ trailing 91 20 / 91 21) + T4 + T6.
  Bytes t2;
  // Main group: 90 00 00
  t2.insert(t2.end(), {0x90, 0x00, 0x00});
  // State 60 20: 90 14 <stickB>, 90 10 <stickA>
  t2.insert(t2.end(), {0x60, 0x20, 0x90, 0x14, uint8_t(kBase + 1), 0x90, 0x10, uint8_t(kBase + 0)});
  // State 60 21: 90 14, 90 10, a1 00..07, a0 00, plus trailing body 91 20 07 91 21 15
  t2.insert(t2.end(), {0x60, 0x21, 0x90, 0x14, uint8_t(kBase + 1), 0x90, 0x10, uint8_t(kBase + 0)});
  for (uint8_t c = 0; c < (omit_a1_07 ? 7 : 8); ++c) {
    t2.insert(t2.end(), {0xA1, c, uint8_t(kBase + 2 + c)});
  }
  t2.insert(t2.end(), {0xA0, 0x00, uint8_t(kBase + 10)});
  t2.insert(t2.end(), {0x91, 0x20, 0x07, 0x91, 0x21, 0x15});
  t2.push_back(0x00);

  Bytes cat{'C', 'A', 'T', 0};
  cat.resize(0x18, 0);
  cat.insert(cat.end(), t2.begin(), t2.end());
  cat.resize(size_t(tpr::Al(cat.size(), 8)), 0);
  const uint32_t t4_off = uint32_t(cat.size());
  Bytes t4_rec(0x40, 0x55);
  be::PackIntoU32(t4_rec, 0, 0x00030003u);
  be::PackIntoU32(t4_rec, 4, 0xFFFFFFFFu);
  cat.insert(cat.end(), t4_rec.begin(), t4_rec.end());
  cat.insert(cat.end(), {0xFF, 0xFF, 0x00, 0x00});
  cat.resize(size_t(tpr::Al(cat.size(), 8)), 0);
  const uint32_t t6_off = uint32_t(cat.size());
  cat.insert(cat.end(), 0x18, 0x77);
  cat.resize(size_t(tpr::Al(cat.size(), 8)), 0);
  const uint32_t dir_off = uint32_t(cat.size());
  for (auto [typ, off] : std::array<std::pair<uint8_t, uint32_t>, 3>{{{2, 0x18}, {4, t4_off}, {6, t6_off}}}) {
    cat.insert(cat.end(), {1, 0, typ, 0});
    PutU32(cat, off);
  }
  cat.resize(cat.size() + 8, 0);
  cat.resize(size_t(tpr::Al(cat.size(), 16)), 0);
  be::PackIntoU32(cat, 4, dir_off);
  out.cat_bytes = std::move(cat);
  return out;
}

void TestDonorSpecs() {
  const auto ryu = props::NunchuckDonorForCharacter(4);
  CHECK(ryu.has_value() && ryu->character == 4 && std::string(ryu->tpr_name) == "ryu00.tpr" &&
        std::string(ryu->cat_name) == "ryu00.cat");
  const auto jan = props::NunchuckDonorForCharacter(2);
  CHECK(jan.has_value() && jan->character == 2 && std::string(jan->tpr_name) == "jan00.tpr" &&
        std::string(jan->cat_name) == "jan00.cat");
  CHECK(!props::NunchuckDonorForCharacter(0).has_value());
  CHECK(!props::NunchuckDonorForCharacter(8).has_value());
  CHECK(!props::NunchuckDonorForCharacter(24).has_value());
}

void TestSyntheticExtractAndRoundTrip() {
  const SyntheticDonor donor = BuildSyntheticDonor();
  std::string err;
  const auto res = props::ExtractNunchuckSidecar(donor.tpr_bytes, donor.cat_bytes, &err);
  CHECK(res.has_value());
  if (!res) {
    std::printf("  unexpected error: %s\n", err.c_str());
    return;
  }
  CHECK(res->object_count == 11);
  CHECK(res->tex_count == 2);  // only tx 1 and 3 kept (body tx 0 and 2 dropped)
  CHECK(res->vb_count == 11);
  CHECK(res->ib_count == 11);  // dense remap of the 11 nunchuck Decl::head[2] IBUFs (body IBs dropped)
  CHECK(res->tpr_sha256 == doa4::Sha256(res->tpr));

  // Round-trip parse built TPR.
  const tpr::Xpr x = tpr::Xpr::Parse(res->tpr);
  const auto u = x.OfType(tpr::MakeFourcc("USER"));
  CHECK(u.size() == 4 && u == std::vector<size_t>({0, 1, 2, 3}));
  for (const auto& [orig_off, no] : x.orig_offs) {
    (void)no;
    CHECK(((12u + orig_off) % 4u) == 0u);  // every XPR2 resource descriptor must be 4-byte aligned
  }
  const auto u0 = be::Reader({x.res[0].blob.data(), x.res[0].blob.size()}).U32s(0, 12);
  CHECK(u0[2] == 2 && u0[3] == 4);
  CHECK(u0[4] == 11 && u0[5] == 6);
  CHECK(u0[6] == 11 && u0[7] == 17);

  const auto geos = tpr::ParseMdlGeo({x.res[1].blob.data(), x.res[1].blob.size()});
  const auto infos = tpr::ParseMdlInfo({x.res[2].blob.data(), x.res[2].blob.size()});
  const auto nodes = tpr::ParseHie({x.res[3].blob.data(), x.res[3].blob.size()});
  CHECK(geos.size() == 11 && infos.size() == 11 && nodes.size() == 11);
  for (uint32_t i = 0; i < 11; ++i) {
    CHECK(geos[i].NodeIndex() == i);
    CHECK(infos[i].words[1] == i);
    CHECK(infos[i].palette.empty());
    CHECK(geos[i].decls[0].Vb() == i);
    CHECK(geos[i].decls[0].head[2] == i);  // Decl::head[2] remapped to dense IBUF 0..10
    const uint32_t mesh_idx = be::Reader({geos[i].meshes[0].data(), geos[i].meshes[0].size()}).U32(0);
    CHECK(mesh_idx == (i == 1 ? 1u : 0u));  // Mesh word 0 (submesh index) preserved untouched
    const auto mts = tpr::MeshTextures({geos[i].meshes[0].data(), geos[i].meshes[0].size()});
    CHECK(mts.size() == 1 && mts[0].texture == (i < 2 ? 0u : 1u));
  }
  // Hie topological order preserved: node 0 is stick B root (id=1, parent=-1, children=[2,3]), node 1 is blur root (id=10).
  CHECK(nodes[0].id == 1 && nodes[0].parent == -1 && nodes[0].children == std::vector<int64_t>({2, 3}));
  CHECK(nodes[1].id == 10 && nodes[1].parent == -1 && nodes[1].children.empty());
  CHECK(nodes[2].id == 0 && nodes[2].parent == 0 && nodes[2].children.empty());
  CHECK(nodes[3].id == 2 && nodes[3].parent == 0 && nodes[3].children == std::vector<int64_t>({4}));
  CHECK(nodes[10].id == 9 && nodes[10].parent == 9 && nodes[10].children.empty());

  // Round-trip parse built CAT: only 60 20 (2 items) and 60 21 (11 items); trailing 91 20 / 91 21 stripped, and
  // type-6 omitted so sub_82355340 -> sub_82455FC8 never overwrites the DOA2U/DOA3 body's per-slot shading block.
  const auto dir = tpr::CatDir(res->cat);
  std::map<uint16_t, uint32_t> dm(dir.begin(), dir.end());
  CHECK(dm.count(2) == 1 && dm.count(4) == 1 && dm.count(6) == 0);
  const auto [groups, end_off] = tpr::ParseT2(res->cat, dm[2]);
  (void)end_off;
  CHECK(groups.size() == 3);  // empty main group + state 0x20 + state 0x21
  CHECK(groups[0].items.empty());
  CHECK(groups[1].kind == tpr::T2Group::Kind::kState && groups[1].value == 0x20 && groups[1].items.size() == 2);
  CHECK(groups[1].items[0].first == 0x9014u && groups[1].items[0].second == 1);
  CHECK(groups[1].items[1].first == 0x9010u && groups[1].items[1].second == 0);
  CHECK(groups[2].kind == tpr::T2Group::Kind::kState && groups[2].value == 0x21 && groups[2].items.size() == 11);
  CHECK(groups[2].items[0].first == 0x9014u && groups[2].items[0].second == 1);
  CHECK(groups[2].items[1].first == 0x9010u && groups[2].items[1].second == 0);
  for (uint8_t c = 0; c < 8; ++c) {
    CHECK(groups[2].items[2 + c].first == uint32_t(0xA100u + c) && groups[2].items[2 + c].second == uint8_t(2 + c));
  }
  CHECK(groups[2].items[10].first == 0xA000u && groups[2].items[10].second == 10);
}

void TestMalformedInputsRejected() {
  std::string err;
  // Palette on nunchuck object rejected.
  {
    const auto d = BuildSyntheticDonor(/*corrupt_palette=*/true);
    CHECK(!props::ExtractNunchuckSidecar(d.tpr_bytes, d.cat_bytes, &err).has_value() && !err.empty());
  }
  // Hie parent outside kept objects rejected.
  {
    const auto d = BuildSyntheticDonor(/*corrupt_palette=*/false, /*corrupt_parent=*/true);
    CHECK(!props::ExtractNunchuckSidecar(d.tpr_bytes, d.cat_bytes, &err).has_value() && !err.empty());
  }
  // Missing a1 07 rejected.
  {
    const auto d = BuildSyntheticDonor(/*corrupt_palette=*/false, /*corrupt_parent=*/false, /*omit_a1_07=*/true);
    CHECK(!props::ExtractNunchuckSidecar(d.tpr_bytes, d.cat_bytes, &err).has_value() && !err.empty());
  }
  // Garbage inputs never throw.
  {
    const Bytes junk = {1, 2, 3, 4};
    CHECK(!props::ExtractNunchuckSidecar(junk, junk, &err).has_value() && !err.empty());
  }
}

void TestReadAfsEntryByName() {
  // Build a valid 2-entry AFS archive in memory: "ryu00.tpr" and "jan00.cat".
  Bytes body0 = {'X', 'P', 'R', '2', 1, 2, 3, 4};
  Bytes body1 = {'C', 'A', 'T', 0, 5, 6};
  Bytes raw(0x2000, 0);
  raw[0] = 'A';
  raw[1] = 'F';
  raw[2] = 'S';
  raw[3] = 0;
  auto put_le = [&](size_t at, uint32_t v) {
    raw[at] = uint8_t(v);
    raw[at + 1] = uint8_t(v >> 8);
    raw[at + 2] = uint8_t(v >> 16);
    raw[at + 3] = uint8_t(v >> 24);
  };
  put_le(4, 2);           // count
  put_le(8, 0x800);       // entry 0 off
  put_le(12, uint32_t(body0.size()));
  put_le(16, 0x1000);     // entry 1 off
  put_le(20, uint32_t(body1.size()));
  put_le(24, 0x1800);     // names off
  put_le(28, 96);         // names size
  std::memcpy(raw.data() + 0x800, body0.data(), body0.size());
  std::memcpy(raw.data() + 0x1000, body1.data(), body1.size());
  std::memcpy(raw.data() + 0x1800, "ryu00.tpr", 9);
  std::memcpy(raw.data() + 0x1800 + 48, "jan00.cat", 9);

  afs::MemorySource src(raw);
  std::string err;
  const auto toc = afs::ReadToc(src, &err);
  CHECK(toc.has_value());
  if (!toc) return;
  const auto got0 = props::ReadAfsEntryByName(src, *toc, "RYU00.TPR", &err);
  const auto got1 = props::ReadAfsEntryByName(src, *toc, "jan00.cat", &err);
  const auto miss = props::ReadAfsEntryByName(src, *toc, "missing.tpr", &err);
  CHECK(got0.has_value() && *got0 == body0);
  CHECK(got1.has_value() && *got1 == body1);
  CHECK(!miss.has_value());
}

void TestAttachNunchuckPartsAndSplits() {
  lib::Entry e_ryu_d2;
  e_ryu_d2.costume.character = 4;
  e_ryu_d2.costume.source = "doa2u";
  e_ryu_d2.costume.label = "ryu01";
  e_ryu_d2.outfit = lib::Outfit{};

  lib::Entry e_jan_d3;
  e_jan_d3.costume.character = 2;
  e_jan_d3.costume.source = "doa3";
  e_jan_d3.costume.label = "jan00";
  e_jan_d3.outfit = lib::Outfit{};

  lib::Entry e_custom;
  e_custom.costume.character = 4;
  e_custom.costume.source = "custom";
  e_custom.costume.label = "ryu99";
  e_custom.outfit = lib::Outfit{};

  lib::Entry e_kas_d2;
  e_kas_d2.costume.character = 5;
  e_kas_d2.costume.source = "doa2u";
  e_kas_d2.costume.label = "kas00";
  e_kas_d2.outfit = lib::Outfit{};

  std::vector<lib::Entry> list = {e_ryu_d2, e_jan_d3, e_custom, e_kas_d2};

  co::Extra ex_ryu{4, 1640, 1641, -1, "ryu01", 0xFFFF, 0xFFFF, "doa2u/ryu01", {{1640, 1641, 0xFFFF, 0xFFFF}}};
  co::Extra ex_jan{2, 1642, 1643, -1, "jan00", 0xFFFF, 0xFFFF, "doa3/jan00", {{1642, 1643, 0xFFFF, 0xFFFF}}};
  co::Extra ex_cus{4, 1644, 1645, -1, "ryu99", 0xFFFF, 0xFFFF, "custom/ryu99", {{1644, 1645, 0xFFFF, 0xFFFF}}};
  co::Extra ex_kas{5, 1646, 1647, -1, "kas00", 0xFFFF, 0xFFFF, "doa2u/kas00", {{1646, 1647, 0xFFFF, 0xFFFF}}};
  std::vector<co::Extra> extras = {ex_ryu, ex_jan, ex_cus, ex_kas};

  std::vector<co::SplitRecord> srs = {
      {"doa2u/ryu01", 4, {{{"ryu01-pv.tpr", 0x2E0000}, {"ryu01-whole.cat", 0xD0000}}}, {}, false, true, false},
      {"doa3/jan00", 2, {{{"jan00-pv.tpr", 0x2B0000}, {"jan00-whole.cat", 0xC0000}}}, {}, false, true, false},
      {"custom/ryu99", 4, {{{"ryu99.tpr", 0x1300000}, {"ryu99.cat", 0x10000}}}, {}, false, true, false},
      {"doa2u/kas00", 5, {{{"kas00-pv.tpr", 0x200000}, {"kas00-whole.cat", 0x80000}}}, {}, false, true, false},
  };
  const std::map<uint32_t, props::AttachedPart> parts = {
      {4, {1700, 1701, 0xEA000, 0x400, "ryu_nunchuck.tpr", "ryu_nunchuck.cat"}},
      {2, {1702, 1703, 0xEC000, 0x400, "jan_nunchuck.tpr", "jan_nunchuck.cat"}},
  };

  const size_t n = props::AttachNunchuckParts(list, extras, srs, parts);
  CHECK(n == 2);
  CHECK(extras[0].part_tpr == 1700 && extras[0].part_cat == 1701);
  CHECK(extras[0].records[0].part_tpr == 1700 && extras[0].records[0].part_cat == 1701);
  CHECK(extras[1].part_tpr == 1702 && extras[1].part_cat == 1703);
  CHECK(extras[2].part_tpr == 0xFFFF && extras[2].part_cat == 0xFFFF);  // custom untouched
  CHECK(extras[3].part_tpr == 0xFFFF && extras[3].part_cat == 0xFFFF);  // kasumi untouched
  CHECK(srs[0].outfit_part && !srs[0].without_part && srs[0].parts.size() == 1);
  CHECK(srs[1].outfit_part && !srs[1].without_part && srs[1].parts.size() == 1);
  CHECK(!srs[2].outfit_part && srs[2].without_part);

  // WriteSplitsAndCheck writes kPropPartSplit (0x1200000, 0x200000) only for characters whose
  // retail kSplitTable entry is {0, 0} (Ryu). Characters that already have a non-zero retail
  // split (Jann Lee, whose retail janAA.tpr is 0x323800 bytes) must keep their retail split
  // untouched so retail part-1 loads never overrun into the next fighter slot's TPR buffer.
  {
    std::map<uint32_t, uint8_t> mem;
    const auto put_be32 = [&](uint32_t a, uint32_t v) {
      mem[a + 0] = uint8_t((v >> 24) & 0xFF);
      mem[a + 1] = uint8_t((v >> 16) & 0xFF);
      mem[a + 2] = uint8_t((v >> 8) & 0xFF);
      mem[a + 3] = uint8_t(v & 0xFF);
    };
    constexpr uint32_t kRetailJanTprSplit = 0x01000000u;  // leaves 4 MiB >= janAA.tpr (0x323800)
    constexpr uint32_t kRetailJanCatSplit = 0x00200000u;
    put_be32(co::kSplitTable + 8 * 2, kRetailJanTprSplit);
    put_be32(co::kSplitTable + 8 * 2 + 4, kRetailJanCatSplit);

    std::set<uint32_t> written_addrs;
    doa4::GuestBytes guest{
        [&](uint32_t a) -> uint8_t {
          const auto it = mem.find(a);
          return it == mem.end() ? 0 : it->second;
        },
        [&](uint32_t a, uint8_t v) {
          mem[a] = v;
          written_addrs.insert(a);
        },
    };
    const auto refused = co::WriteSplitsAndCheck(guest, srs);
    CHECK(refused.empty());
    // Ryu (4) started at {0, 0} -> receives kPropPartSplit.
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 4) == co::kPropPartSplit.tpr);
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 4 + 4) == co::kPropPartSplit.cat);
    // Jann Lee (2) already had a non-zero retail split -> preserved untouched, no writes to his row.
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 2) == kRetailJanTprSplit);
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 2 + 4) == kRetailJanCatSplit);
    CHECK(co::kWholeTpr - guest.ReadBe32(co::kSplitTable + 8 * 2) >= 0x323800u);
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 8) == 0);  // Leon untouched
    CHECK(written_addrs.size() == 8);                     // only Ryu's 8 bytes written
  }

  // Fallback when a guest table entry is {0, 0} for both Ryu and Jann Lee (synthetic zero guest).
  {
    std::map<uint32_t, uint8_t> mem;
    doa4::GuestBytes guest{
        [&](uint32_t a) -> uint8_t {
          const auto it = mem.find(a);
          return it == mem.end() ? 0 : it->second;
        },
        [&](uint32_t a, uint8_t v) { mem[a] = v; },
    };
    const auto refused = co::WriteSplitsAndCheck(guest, srs);
    CHECK(refused.empty());
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 4) == co::kPropPartSplit.tpr);
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 4 + 4) == co::kPropPartSplit.cat);
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 2) == co::kPropPartSplit.tpr);
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 2 + 4) == co::kPropPartSplit.cat);
    CHECK(guest.ReadBe32(co::kSplitTable + 8 * 8) == 0);
    CHECK(mem.size() == 16);
  }
}

void TestRealChroneIfPresent() {
  const char* p = std::getenv("DOA4_TEST_CHRONE");
  if (!p || !*p) return;
  const auto src = afs::FileSource::Open(std::filesystem::path(p));
  CHECK(src != nullptr);
  if (!src) return;
  std::string err;
  const auto toc = afs::ReadToc(*src, &err);
  CHECK(toc.has_value());
  if (!toc) return;
  for (uint32_t chr : {4u, 2u}) {
    const auto donor = props::NunchuckDonorForCharacter(chr);
    CHECK(donor.has_value());
    const auto dtpr = props::ReadAfsEntryByName(*src, *toc, donor->tpr_name, &err);
    const auto dcat = props::ReadAfsEntryByName(*src, *toc, donor->cat_name, &err);
    CHECK(dtpr.has_value() && dcat.has_value());
    if (!dtpr || !dcat) continue;
    const auto res = props::ExtractNunchuckSidecar(*dtpr, *dcat, &err);
    CHECK(res.has_value());
    if (!res) {
      std::printf("  real %s failed: %s\n", donor->label, err.c_str());
      continue;
    }
    CHECK(res->object_count == 11);
    CHECK(res->tex_count == 6);
    CHECK(res->vb_count == 11);
    CHECK(res->ib_count == 11);
    CHECK(res->tpr.size() <= co::kWholeTpr - co::kPropPartSplit.tpr);
    CHECK(res->cat.size() <= co::kWholeCat - co::kPropPartSplit.cat);
    // Round-trip parse built real TPR and CAT, and verify every Decl::head[2] IBUF index is in range and aligned.
    const tpr::Xpr x = tpr::Xpr::Parse(res->tpr);
    for (const auto& [orig_off, no] : x.orig_offs) {
      (void)no;
      CHECK(((12u + orig_off) % 4u) == 0u);
    }
    const auto rgeos = tpr::ParseMdlGeo({x.res[1].blob.data(), x.res[1].blob.size()});
    CHECK(rgeos.size() == 11);
    for (size_t gi = 0; gi < rgeos.size(); ++gi) {
      CHECK(rgeos[gi].decls.size() == 1);
      CHECK(rgeos[gi].decls[0].head[2] == gi);
      CHECK(rgeos[gi].decls[0].Vb() == gi);
    }
    CHECK(tpr::ParseMdlInfo({x.res[2].blob.data(), x.res[2].blob.size()}).size() == 11);
    CHECK(tpr::ParseHie({x.res[3].blob.data(), x.res[3].blob.size()}).size() == 11);
    const auto dir = tpr::CatDir(res->cat);
    CHECK(!dir.empty());
    std::printf("  real %s: tpr=%zu B cat=%zu B tex=%u vb=%u ib=%u\n", donor->label, res->tpr.size(), res->cat.size(),
                res->tex_count, res->vb_count, res->ib_count);
  }
}

}  // namespace

int main() {
  TestDonorSpecs();
  TestSyntheticExtractAndRoundTrip();
  TestMalformedInputsRejected();
  TestReadAfsEntryByName();
  TestAttachNunchuckPartsAndSplits();
  TestRealChroneIfPresent();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
