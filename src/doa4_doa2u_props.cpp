// Runtime virtual part-1 prop sidecar extractor for DOA2U/DOA3 costumes: see doa4_doa2u_props.h.
#include "doa4_doa2u_props.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <set>
#include <stdexcept>
#include <utility>

#include "doa4_sha256.h"
#include "doa4_suitconv_be.h"
#include "doa4_suitconv_tpr.h"

namespace doa4::doa2u_props {
namespace {

namespace tpr = doa4::suitconv::tpr;
namespace be = doa4::suitconv::be;
using Bytes = std::vector<uint8_t>;

constexpr uint8_t kDoa4TxHead[16] = {0, 3, 0, 1, 0, 0, 0, 0, 0xff, 0xff, 0, 0, 0xff, 0xff, 0, 0};
constexpr uint8_t kDoa4VbHead[12] = {0, 1, 0, 1, 0, 0, 0, 0, 0xff, 0xff, 0, 0};
constexpr uint8_t kDoa4IbHead[12] = {0, 2, 0, 1, 0, 0, 0, 0, 0xff, 0xff, 0, 0};

std::span<const uint8_t> S(const Bytes& b) { return {b.data(), b.size()}; }

void PutU32(Bytes& out, uint32_t v) {
  out.push_back(uint8_t(v >> 24));
  out.push_back(uint8_t(v >> 16));
  out.push_back(uint8_t(v >> 8));
  out.push_back(uint8_t(v));
}

bool IsNunchuckState20Code(uint32_t code) { return code == 0x9014u || code == 0x9010u; }

bool IsNunchuckState21Code(uint32_t code) {
  return code == 0x9014u || code == 0x9010u || (code >= 0xA100u && code <= 0xA107u) || code == 0xA000u;
}

bool AsciiEqualsIgnoreCase(std::string_view a, std::string_view b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i]))) return false;
  }
  return true;
}

struct TexSpan {
  Bytes desc;
  Bytes span;
  uint64_t base = 0;
  uint64_t mip = 0;
};

}  // namespace

std::optional<DonorSpec> NunchuckDonorForCharacter(uint32_t character) {
  if (character == costumes::kRyuCharacter) return DonorSpec{character, "ryu00.tpr", "ryu00.cat", "ryu_nunchuck"};
  if (character == costumes::kJannLeeCharacter) return DonorSpec{character, "jan00.tpr", "jan00.cat", "jan_nunchuck"};
  return std::nullopt;
}

std::optional<ExtractedSidecar> ExtractNunchuckSidecar(std::span<const uint8_t> donor_tpr,
                                                       std::span<const uint8_t> donor_cat, std::string* error) {
  auto fail = [&](const std::string& msg) -> std::optional<ExtractedSidecar> {
    if (error) *error = msg;
    return std::nullopt;
  };
  try {
    // 1. Parse donor .cat directory and locate the type-2 nunchuck state groups (60 20 and 60 21).
    const auto cat_dir = tpr::CatDir(donor_cat);
    std::map<uint16_t, uint32_t> cat_map;
    for (const auto& [typ, off] : cat_dir) cat_map.emplace(typ, off);
    const auto t2_it = cat_map.find(2);
    if (t2_it == cat_map.end()) return fail("donor .cat has no type-2 draw table");

    const auto [groups, t2_end] = tpr::ParseT2(donor_cat, t2_it->second);
    (void)t2_end;
    std::optional<tpr::T2Group> g20, g21;
    for (const auto& g : groups) {
      if (g.kind != tpr::T2Group::Kind::kState) continue;
      if (g.value == 0x20 && !g20) {
        tpr::T2Group kept;
        kept.kind = tpr::T2Group::Kind::kState;
        kept.value = 0x20;
        for (const auto& [code, id] : g.items) {
          if (IsNunchuckState20Code(code)) kept.items.emplace_back(code, id);
        }
        g20 = std::move(kept);
      } else if (g.value == 0x21 && !g21) {
        tpr::T2Group kept;
        kept.kind = tpr::T2Group::Kind::kState;
        kept.value = 0x21;
        for (const auto& [code, id] : g.items) {
          if (IsNunchuckState21Code(code)) kept.items.emplace_back(code, id);
        }
        g21 = std::move(kept);
      }
    }
    if (!g20 || !g21) return fail("donor .cat is missing state 0x20 or 0x21 nunchuck entries");

    bool has20_10 = false, has20_14 = false;
    for (const auto& [code, id] : g20->items) {
      (void)id;
      if (code == 0x9010u) has20_10 = true;
      if (code == 0x9014u) has20_14 = true;
    }
    bool has21_10 = false, has21_14 = false, has21_a0 = false;
    uint32_t a1_mask = 0;
    for (const auto& [code, id] : g21->items) {
      (void)id;
      if (code == 0x9010u) has21_10 = true;
      if (code == 0x9014u) has21_14 = true;
      if (code == 0xA000u) has21_a0 = true;
      if (code >= 0xA100u && code <= 0xA107u) a1_mask |= (1u << (code - 0xA100u));
    }
    if (!has20_10 || !has20_14 || !has21_10 || !has21_14 || a1_mask != 0xFFu || !has21_a0) {
      return fail("donor .cat nunchuck entries are incomplete");
    }

    std::set<uint8_t> kept_oid_set;
    for (const auto& [code, id] : g20->items) {
      (void)code;
      kept_oid_set.insert(id);
    }
    for (const auto& [code, id] : g21->items) {
      (void)code;
      kept_oid_set.insert(id);
    }
    const std::vector<uint8_t> kept_oids(kept_oid_set.begin(), kept_oid_set.end());
    if (kept_oids.empty() || kept_oids.size() > 32) return fail("unexpected nunchuck object count");

    std::map<uint8_t, uint8_t> oid_map;
    for (size_t i = 0; i < kept_oids.size(); ++i) oid_map[kept_oids[i]] = uint8_t(i);

    // 2. Parse donor .tpr XPR2 resources.
    const tpr::Xpr xpr = tpr::Xpr::Parse(donor_tpr);
    static constexpr tpr::Fourcc kUser = tpr::MakeFourcc("USER"), kTx = tpr::MakeFourcc("TX2D"),
                                 kVb = tpr::MakeFourcc("VBUF"), kIb = tpr::MakeFourcc("IBUF");
    const auto user_idxs = xpr.OfType(kUser);
    if (user_idxs.size() != 4 || user_idxs != std::vector<size_t>{0, 1, 2, 3}) {
      return fail("donor .tpr does not have USER resources at 0..3");
    }
    const auto geos = tpr::ParseMdlGeo(S(xpr.res[1].blob));
    const auto infos = tpr::ParseMdlInfo(S(xpr.res[2].blob));
    const auto nodes = tpr::ParseHie(S(xpr.res[3].blob));
    if (geos.size() != infos.size()) return fail("donor .tpr MdlGeo/MdlInfo object count mismatch");

    std::vector<Bytes> all_tx, all_vb, all_ib;
    std::vector<uint64_t> data_addrs;
    for (const tpr::Res& r : xpr.res) {
      if (r.type == kTx) {
        all_tx.push_back(r.blob);
        data_addrs.push_back(tpr::TexAddrs(S(r.blob)).first);
      } else if (r.type == kVb) {
        all_vb.push_back(r.blob);
        data_addrs.push_back(tpr::BufSpan(S(r.blob)).first);
      } else if (r.type == kIb) {
        all_ib.push_back(r.blob);
        data_addrs.push_back(tpr::BufSpan(S(r.blob)).first);
      }
    }
    std::sort(data_addrs.begin(), data_addrs.end());
    data_addrs.push_back(xpr.data.size());

    // 3. Validate kept objects and collect their Hie nodes, VBs, IBs, and TX2Ds.
    std::map<int64_t, size_t> hie_by_nid;
    for (size_t hi = 0; hi < nodes.size(); ++hi) hie_by_nid[nodes[hi].id] = hi;

    std::set<size_t> kept_hie_set;
    std::set<uint32_t> used_vb_set, used_ib_set, used_tx_set;
    for (uint8_t old_oid : kept_oids) {
      if (old_oid >= geos.size()) return fail("donor .tpr missing nunchuck object");
      const tpr::ObjGeo& g = geos[old_oid];
      const tpr::ObjInfo& inf = infos[old_oid];
      if (!inf.palette.empty()) return fail("nunchuck object unexpectedly carries a bone palette");
      if (g.NodeIndex() != old_oid || inf.words[1] != old_oid) {
        return fail("nunchuck object node index does not match object index");
      }
      const auto hit = hie_by_nid.find(old_oid);
      if (hit == hie_by_nid.end()) return fail("donor .tpr Hie missing nunchuck node");
      kept_hie_set.insert(hit->second);

      for (const tpr::Decl& d : g.decls) {
        for (const Bytes& tail : d.tails) {
          const uint32_t vb = be::Reader(S(tail)).U32(0);
          if (vb >= all_vb.size()) return fail("nunchuck Decl VBUF index out of range");
          used_vb_set.insert(vb);
        }
      }
      for (const Bytes& m : g.meshes) {
        const uint32_t ib = be::Reader(S(m)).U32(0);
        if (ib >= all_ib.size()) return fail("nunchuck mesh IBUF index out of range");
        used_ib_set.insert(ib);
        for (const tpr::MeshTexture& mt : tpr::MeshTextures(S(m))) {
          if (mt.texture == 0xFFFFFFFFu) continue;
          if (mt.texture >= all_tx.size()) return fail("nunchuck mesh TX2D index out of range");
          used_tx_set.insert(mt.texture);
        }
      }
    }

    // Verify kept Hie nodes form self-contained root subtrees (every parent is -1 or another kept Hie node).
    const std::vector<size_t> kept_hies(kept_hie_set.begin(), kept_hie_set.end());
    std::map<size_t, int64_t> hie_remap;
    for (size_t i = 0; i < kept_hies.size(); ++i) hie_remap[kept_hies[i]] = int64_t(i);

    std::vector<tpr::Node> new_nodes;
    new_nodes.reserve(kept_hies.size());
    for (size_t old_hi : kept_hies) {
      const tpr::Node& src = nodes[old_hi];
      int64_t new_parent = -1;
      if (src.parent >= 0) {
        const auto pit = hie_remap.find(static_cast<size_t>(src.parent));
        if (pit == hie_remap.end()) return fail("nunchuck Hie node parent lies outside kept objects");
        new_parent = pit->second;
      }
      std::vector<int64_t> new_children;
      for (int64_t ch : src.children) {
        if (ch < 0) continue;
        const auto cit = hie_remap.find(static_cast<size_t>(ch));
        if (cit != hie_remap.end()) new_children.push_back(cit->second);
      }
      const auto oit = oid_map.find(uint8_t(src.id));
      if (oit == oid_map.end()) return fail("internal Hie node id map mismatch");
      new_nodes.push_back(tpr::Node::FromBytes(S(src.mat_bytes), oit->second, new_parent, std::move(new_children)));
    }

    // 4. Build dense resource remaps for TX2D, VBUF, IBUF.
    const std::vector<uint32_t> used_tx(used_tx_set.begin(), used_tx_set.end());
    const std::vector<uint32_t> used_vb(used_vb_set.begin(), used_vb_set.end());
    const std::vector<uint32_t> used_ib(used_ib_set.begin(), used_ib_set.end());
    std::map<uint32_t, uint32_t> tx_map, vb_map, ib_map;
    for (size_t i = 0; i < used_tx.size(); ++i) tx_map[used_tx[i]] = uint32_t(i);
    for (size_t i = 0; i < used_vb.size(); ++i) vb_map[used_vb[i]] = uint32_t(i);
    for (size_t i = 0; i < used_ib.size(); ++i) ib_map[used_ib[i]] = uint32_t(i);

    std::vector<tpr::ObjGeo> new_geos;
    std::vector<tpr::ObjInfo> new_infos;
    new_geos.reserve(kept_oids.size());
    new_infos.reserve(kept_oids.size());
    for (size_t i = 0; i < kept_oids.size(); ++i) {
      const uint8_t old_oid = kept_oids[i];
      const uint32_t new_oid = uint32_t(i);

      tpr::ObjGeo g = geos[old_oid];
      be::PackIntoU32(g.pre, 4, new_oid);
      for (tpr::Decl& d : g.decls) {
        for (Bytes& tail : d.tails) {
          const uint32_t old_vb = be::Reader(S(tail)).U32(0);
          be::PackIntoU32(tail, 0, vb_map.at(old_vb));
        }
      }
      for (Bytes& m : g.meshes) {
        const uint32_t old_ib = be::Reader(S(m)).U32(0);
        m = tpr::MeshPatch(S(m), ib_map.at(old_ib), std::nullopt, std::nullopt, std::nullopt,
                           [&](uint32_t t) -> uint64_t { return tx_map.at(t); });
      }
      new_geos.push_back(std::move(g));

      tpr::ObjInfo inf = infos[old_oid];
      inf.words[1] = new_oid;
      new_infos.push_back(std::move(inf));
    }

    // 5. Extract raw texture spans and VB/IB buffers, then pack into a standalone DOA4 XPR2 .tpr.
    std::vector<TexSpan> textures;
    textures.reserve(used_tx.size());
    for (uint32_t tid : used_tx) {
      const Bytes& desc = all_tx[tid];
      if (desc.size() != 0x28 || std::memcmp(desc.data(), kDoa4TxHead, 16) != 0) {
        return fail("unexpected donor TX2D descriptor header");
      }
      const auto [base, mip] = tpr::TexAddrs(S(desc));
      const auto nxt_it = std::upper_bound(data_addrs.begin(), data_addrs.end(), base);
      if (nxt_it == data_addrs.end()) return fail("donor TX2D base past data section");
      const uint64_t nxt = *nxt_it;
      if (mip != 0 && !(base < mip && mip < nxt)) return fail("donor TX2D mip chain outside span");
      const uint64_t end = std::min<uint64_t>(nxt, xpr.data.size());
      TexSpan ts;
      ts.desc = desc;
      ts.base = base;
      ts.mip = mip;
      ts.span.assign(xpr.data.begin() + std::min<uint64_t>(base, end), xpr.data.begin() + end);
      textures.push_back(std::move(ts));
    }

    auto slice_buf = [&](const Bytes& desc, Bytes& out_bytes) -> bool {
      const auto [base, sz] = tpr::BufSpan(S(desc));
      if (uint64_t(base) + uint64_t(sz) > xpr.data.size()) return false;
      out_bytes.assign(xpr.data.begin() + base, xpr.data.begin() + base + sz);
      return true;
    };

    Bytes data;
    std::vector<Bytes> tex_descs;
    tex_descs.reserve(textures.size());
    for (const TexSpan& t : textures) {
      const uint64_t pos = tpr::Al(data.size(), 0x1000);
      data.resize(static_cast<size_t>(pos), 0);
      data.insert(data.end(), t.span.begin(), t.span.end());
      const int64_t mip_new = t.mip ? static_cast<int64_t>(pos) + int64_t(t.mip) - int64_t(t.base) : 0;
      tex_descs.push_back(tpr::TexSet(S(t.desc), static_cast<int64_t>(pos), mip_new));
    }

    std::vector<Bytes> vb_descs, ib_descs;
    vb_descs.reserve(used_vb.size());
    ib_descs.reserve(used_ib.size());
    for (uint32_t vid : used_vb) {
      Bytes buf;
      if (!slice_buf(all_vb[vid], buf)) return fail("donor VBUF span outside data section");
      const uint64_t pos = tpr::Al(data.size(), 0x1000);
      data.resize(static_cast<size_t>(pos), 0);
      const uint64_t padded = tpr::Al(buf.size(), 16);
      data.insert(data.end(), buf.begin(), buf.end());
      data.resize(data.size() + static_cast<size_t>(padded - buf.size()), 0);
      Bytes desc(kDoa4VbHead, kDoa4VbHead + 12);
      PutU32(desc, be::CheckU32(pos | 3u));
      PutU32(desc, be::CheckU32(padded | 2u));
      vb_descs.push_back(std::move(desc));
    }
    for (uint32_t iid : used_ib) {
      Bytes buf;
      if (!slice_buf(all_ib[iid], buf)) return fail("donor IBUF span outside data section");
      const uint64_t pos = tpr::Al(data.size(), 0x1000);
      data.resize(static_cast<size_t>(pos), 0);
      const uint64_t padded = tpr::Al(buf.size(), 16);
      data.insert(data.end(), buf.begin(), buf.end());
      data.resize(data.size() + static_cast<size_t>(padded - buf.size()), 0);
      Bytes desc(kDoa4IbHead, kDoa4IbHead + 12);
      PutU32(desc, be::CheckU32(pos));
      PutU32(desc, be::CheckU32(padded));
      ib_descs.push_back(std::move(desc));
    }
    data.resize(static_cast<size_t>(tpr::Al(data.size(), 0x1000)), 0);

    const uint64_t ntex = tex_descs.size(), nvb = vb_descs.size(), nib = ib_descs.size();
    be::Writer u0;
    for (uint64_t v : {uint64_t(7), uint64_t(4), ntex, uint64_t(4), nvb, 4 + ntex, nib, 4 + ntex + nvb, uint64_t(1),
                       uint64_t(2), uint64_t(3), uint64_t(16)}) {
      u0.U32(v);
    }
    tpr::Xpr out_xpr;
    out_xpr.res.push_back({kUser, u0.Take()});
    out_xpr.res.push_back({kUser, tpr::BuildMdlGeo(new_geos)});
    out_xpr.res.push_back({kUser, tpr::BuildMdlInfo(new_infos)});
    out_xpr.res.push_back({kUser, tpr::BuildHie(new_nodes)});
    for (auto& d : tex_descs) out_xpr.res.push_back({kTx, std::move(d)});
    for (auto& d : vb_descs) out_xpr.res.push_back({kVb, std::move(d)});
    for (auto& d : ib_descs) out_xpr.res.push_back({kIb, std::move(d)});
    out_xpr.data = std::move(data);

    // 6. Build the minimal part-1 .cat (remapped type-2 nunchuck bytecode, plus donor type-4 and type-6 if present).
    auto remap_group = [&](const tpr::T2Group& src) {
      tpr::T2Group dst;
      dst.kind = src.kind;
      dst.value = src.value;
      for (const auto& [code, old_id] : src.items) dst.items.emplace_back(code, oid_map.at(old_id));
      return dst;
    };
    Bytes t2_blob = tpr::T2Bytes(remap_group(*g20));
    const Bytes b21 = tpr::T2Bytes(remap_group(*g21));
    t2_blob.insert(t2_blob.end(), b21.begin(), b21.end());
    t2_blob.push_back(0);

    Bytes out_cat{'C', 'A', 'T', 0};
    out_cat.resize(0x18, 0);
    std::vector<std::pair<uint8_t, uint32_t>> cat_recs;
    cat_recs.emplace_back(2, 0x18u);
    out_cat.insert(out_cat.end(), t2_blob.begin(), t2_blob.end());

    auto put_section = [&](uint8_t typ, std::span<const uint8_t> blob) {
      const uint64_t pos = tpr::Al(out_cat.size(), 8);
      out_cat.resize(static_cast<size_t>(pos), 0);
      cat_recs.emplace_back(typ, be::CheckU32(pos));
      out_cat.insert(out_cat.end(), blob.begin(), blob.end());
    };
    if (const auto t4_it = cat_map.find(4); t4_it != cat_map.end()) {
      const auto recs = tpr::T4Records(donor_cat, t4_it->second);
      Bytes t4_blob;
      for (const Bytes& r : recs) t4_blob.insert(t4_blob.end(), r.begin(), r.end());
      for (uint8_t b : {uint8_t(0xFF), uint8_t(0xFF), uint8_t(0x00), uint8_t(0x00)}) t4_blob.push_back(b);
      put_section(4, S(t4_blob));
    }
    if (const auto t6_it = cat_map.find(6); t6_it != cat_map.end()) {
      const uint64_t off6 = t6_it->second;
      if (off6 + 0x18 <= donor_cat.size()) put_section(6, donor_cat.subspan(static_cast<size_t>(off6), 0x18));
    }
    out_cat.resize(static_cast<size_t>(tpr::Al(out_cat.size(), 8)), 0);
    const uint32_t dir_off = be::CheckU32(out_cat.size());
    for (const auto& [typ, off] : cat_recs) {
      out_cat.push_back(1);
      out_cat.push_back(0);
      out_cat.push_back(typ);
      out_cat.push_back(0);
      PutU32(out_cat, off);
    }
    out_cat.resize(out_cat.size() + 8, 0);
    out_cat.resize(static_cast<size_t>(tpr::Al(out_cat.size(), 16)), 0);
    be::PackIntoU32(out_cat, 4, dir_off);

    ExtractedSidecar result;
    result.tpr = out_xpr.Build(1);
    result.cat = std::move(out_cat);
    result.tpr_sha256 = doa4::Sha256(result.tpr);
    result.object_count = uint32_t(kept_oids.size());
    result.tex_count = uint32_t(ntex);
    result.vb_count = uint32_t(nvb);
    result.ib_count = uint32_t(nib);
    return result;
  } catch (const std::exception& e) {
    return fail(e.what());
  } catch (...) {
    return fail("unknown error extracting nunchuck sidecar");
  }
}

std::optional<std::vector<uint8_t>> ReadAfsEntryByName(const afs::Source& archive, const afs::Toc& toc,
                                                       std::string_view name, std::string* error) {
  auto fail = [&](const std::string& msg) -> std::optional<std::vector<uint8_t>> {
    if (error) *error = msg;
    return std::nullopt;
  };
  if (toc.names_size < uint64_t(toc.count) * 48ull) return fail("AFS name table is shorter than entry count");
  std::vector<uint8_t> table(static_cast<size_t>(toc.count) * 48u);
  if (!archive.Read(toc.names_offset, table.data(), table.size())) return fail("cannot read AFS name table");
  for (uint32_t i = 0; i < toc.count; ++i) {
    const char* raw = reinterpret_cast<const char*>(table.data() + size_t(i) * 48u);
    size_t len = 0;
    while (len < 32 && raw[len] != '\0') ++len;
    if (!AsciiEqualsIgnoreCase(std::string_view(raw, len), name)) continue;
    const uint32_t sz = toc.sizes[i];
    std::vector<uint8_t> data(sz);
    if (sz > 0 && !archive.Read(toc.offsets[i], data.data(), sz)) {
      return fail("cannot read AFS entry " + std::string(name));
    }
    return data;
  }
  return fail("AFS entry not found: " + std::string(name));
}

size_t AttachNunchuckParts(std::span<const library::Entry> list, std::vector<costumes::Extra>& extras,
                           std::vector<costumes::SplitRecord>& split_records,
                           const std::map<uint32_t, AttachedPart>& parts_by_char) {
  if (parts_by_char.empty()) return 0;
  size_t attached = 0;
  for (size_t k = 0; k < list.size() && k < extras.size(); ++k) {
    const library::Entry& e = list[k];
    if (!e.outfit) continue;
    if (!library::IsDoa2uSource(e.costume.source) && !library::IsDoa3Source(e.costume.source)) continue;
    const auto pit = parts_by_char.find(e.costume.character);
    if (pit == parts_by_char.end()) continue;
    costumes::Extra& extra = extras[k];
    if (extra.part_tpr != 0xFFFF || extra.part_cat != 0xFFFF) continue;

    const AttachedPart& part = pit->second;
    extra.part_tpr = part.tpr;
    extra.part_cat = part.cat;
    bool any_without_part = false;
    for (auto& rec : extra.records) {
      if (rec.part_tpr == 0xFFFF && rec.part_cat == 0xFFFF) {
        rec.part_tpr = part.tpr;
        rec.part_cat = part.cat;
      }
      if (rec.part_tpr == 0xFFFF && rec.part_cat == 0xFFFF) any_without_part = true;
    }

    for (auto& sr : split_records) {
      if (sr.character == extra.character && sr.key == extra.key) {
        sr.parts.push_back({{part.tpr_name, part.tpr_size}, {part.cat_name, part.cat_size}});
        sr.outfit_part = true;
        sr.without_part = any_without_part;
        break;
      }
    }
    ++attached;
  }
  return attached;
}

}  // namespace doa4::doa2u_props
