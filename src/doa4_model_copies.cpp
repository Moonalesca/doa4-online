#include "doa4_model_copies.h"

#include <algorithm>
#include <cstring>
#include <map>
#include <new>
#include <optional>
#include <set>
#include <stdexcept>

#include "doa4_library.h"
#include "doa4_suitconv_tpr.h"

namespace doa4::model_copies {
namespace {

namespace tpr = suitconv::tpr;
using Bytes = std::vector<uint8_t>;

[[noreturn]] void Refuse(const std::string& why) { throw std::runtime_error(why); }

// The cat is read whole; a converted cat is well under a megabyte.
constexpr uint64_t kCatLimit = 64ull * 1024 * 1024;
constexpr uint8_t kTexcoord = 5;  // a decl element's usage byte (DeclElem::e) for a texture coordinate

Bytes ReadAll(const afs::Source& s, uint64_t at, uint64_t n, const char* what) {
  if (at > s.size() || n > s.size() - at) Refuse(std::string(what) + " runs past the end of the file");
  Bytes out(static_cast<size_t>(n));
  if (n && !s.Read(at, out.data(), out.size())) Refuse(std::string("cannot read ") + what);
  return out;
}

uint32_t Be32(const Bytes& b, size_t at) {
  return (uint32_t(b[at]) << 24) | (uint32_t(b[at + 1]) << 16) | (uint32_t(b[at + 2]) << 8) | uint32_t(b[at + 3]);
}
void PutBe32(Bytes* b, size_t at, uint32_t v) {
  for (int k = 0; k < 4; ++k) (*b)[at + size_t(k)] = uint8_t(v >> (24 - 8 * k));
}

// The MdlGeo resource (USER resource 1) of an XPR2 file and its offset in the file. Only the header and that resource
// are read. Resources 0-3 must be the four USER resources, as in every DOA4 model (RetailDeclFlags asks the same).
std::pair<Bytes, uint64_t> MdlGeo(const afs::Source& t) {
  const Bytes head = ReadAll(t, 0, 16, "the model header");
  if (std::memcmp(head.data(), "XPR2", 4) != 0) Refuse("the model is not an XPR2 file");
  const uint32_t n = Be32(head, 12);
  if (n < 4 || n > 4096) Refuse("the model has " + std::to_string(n) + " resources");
  const Bytes table = ReadAll(t, 16, uint64_t(n) * 16, "the model's resource table");
  int users = 0;
  for (uint32_t i = 0; i < n; ++i) {
    const bool user = std::memcmp(&table[size_t(i) * 16], "USER", 4) == 0;
    users += user ? 1 : 0;
    if (i < 4 && !user) Refuse("USER resources not at 0..3");
  }
  if (users != 4) Refuse("the model has " + std::to_string(users) + " USER resources, not 4");
  const uint64_t at = 12 + uint64_t(Be32(table, 16 + 4)), size = Be32(table, 16 + 8);
  return {ReadAll(t, at, size, "the model's MdlGeo"), at};
}

struct CatMap {
  std::vector<tpr::T2Group> groups;
  uint32_t start = 0;      // the type-2 map's offset
  uint64_t end = 0;        // just past its end byte
  std::vector<size_t> dir; // offsets of the directory's type-2 entries
};

CatMap ReadCatMap(const Bytes& c) {
  if (c.size() < 16 || std::memcmp(c.data(), "CAT\0", 4) != 0) Refuse("the .cat has no CAT header");
  CatMap m;
  std::optional<uint32_t> t2;
  for (uint64_t q = Be32(c, 4); q + 8 <= c.size(); q += 8) {  // tpr::CatDir's walk
    if (c[size_t(q)] == 0) break;
    if (c[size_t(q) + 2] == 2) {
      t2 = Be32(c, size_t(q) + 4);
      m.dir.push_back(size_t(q));
    }
  }
  if (!t2) Refuse("the .cat has no type-2 map");
  // CatDir's last type-2 value is the map ParseT2 reads elsewhere; every entry is repointed, so they must agree.
  for (size_t q : m.dir)
    if (Be32(c, q + 4) != *t2) Refuse("the .cat has two different type-2 maps");
  m.start = *t2;
  std::tie(m.groups, m.end) = tpr::ParseT2(c, *t2);
  if (m.groups.empty()) Refuse("the type-2 map is empty");
  return m;
}

bool IsMarker(const tpr::T2Group& g, uint8_t v) { return g.kind == tpr::T2Group::Kind::kMarker && g.value == v; }

void PlanOrThrow(const afs::Source& tpr_src, const afs::Source& cat_src, Fix* out) {
  if (cat_src.size() > kCatLimit) Refuse("the .cat is larger than 64 MB");
  const Bytes cat = ReadAll(cat_src, 0, cat_src.size(), "the .cat");
  CatMap map = ReadCatMap(cat);
  const auto [blob, blob_at] = MdlGeo(tpr_src);
  const tpr::ChunkHead h = tpr::ParseChunkHead(blob, 0);
  if (!tpr::MagicIs(h.magic, "MdlGeo")) Refuse("resource 1 is not MdlGeo");
  std::vector<tpr::ObjGeo> geo;
  for (uint32_t o : h.table) geo.push_back(tpr::ObjGeo::Parse(blob, o).first);
  const auto object = [&](uint32_t id) -> const tpr::ObjGeo& {
    if (id >= geo.size()) Refuse("a copy names object " + std::to_string(id) + " of " + std::to_string(geo.size()));
    return geo[id];
  };

  // 1. The reflection group: the shadow group's copies, when each decl of each has a texture coordinate element.
  const bool has2 = std::any_of(map.groups.begin() + 1, map.groups.end(), [](const auto& g) { return IsMarker(g, 2); });
  const auto g4 = std::find_if(map.groups.begin() + 1, map.groups.end(), [](const auto& g) { return IsMarker(g, 4); });
  const auto has_texcoord = [](const tpr::Decl& d) {
    return std::any_of(d.elems.begin(), d.elems.end(), [](const tpr::DeclElem& e) { return e.a != 0xFF && e.e == kTexcoord; });
  };
  bool textured_shadows = false;  // any shadow copy with a texture coordinate element: the DOA2U converter's kind
  if (g4 != map.groups.end())
    for (const auto& [code, id] : g4->items)
      for (const auto& dc : object(id).decls) textured_shadows = textured_shadows || has_texcoord(dc);
  if (!has2 && g4 != map.groups.end() && !g4->items.empty()) {
    bool textured = true;
    for (const auto& [code, id] : g4->items) {
      const auto& ob = object(id);
      textured = textured && !ob.decls.empty() && std::all_of(ob.decls.begin(), ob.decls.end(), has_texcoord);
    }
    if (textured) {
      tpr::T2Group g2;
      g2.kind = tpr::T2Group::Kind::kMarker;
      g2.value = 2;
      g2.items = g4->items;
      // The old map's bytes up to (not including) its end byte, the new group, the end byte; placed at the end of the
      // file (16-aligned) so that no other offset of the cat moves.
      Bytes fresh(cat.begin() + map.start, cat.begin() + int64_t(map.end) - 1);
      const Bytes group = tpr::T2Bytes(g2);
      fresh.insert(fresh.end(), group.begin(), group.end());
      fresh.push_back(0);
      const uint64_t at = (cat.size() + 15) & ~uint64_t(15);
      if (at > 0xFFFFFFFFull) Refuse("the .cat is too large to grow");
      Bytes served = cat;
      served.resize(size_t(at), 0);
      served.insert(served.end(), fresh.begin(), fresh.end());
      served.resize((served.size() + 15) & ~size_t(15), 0);
      for (size_t q : map.dir) PutBe32(&served, q + 4, uint32_t(at));
      // Read back the way the game's walk reads it: the same groups plus the new one.
      const CatMap check = ReadCatMap(served);
      if (check.groups.size() != map.groups.size() + 1 || !IsMarker(check.groups.back(), 2) ||
          check.groups.back().items != g4->items)
        Refuse("the rewritten type-2 map does not read back");
      map.groups.push_back(std::move(g2));
      out->cat = std::move(served);
      out->reflection_added = true;
    }
  }

  // 2. The copies' decl words, as every retail costume keeps them (slim::RetailDeclFlags). Never on a model whose
  // shadow copies are textured (DOA2U): word 8 = 1 gives a copy a dynamic vertex stream outside the model, which the
  // DOA2U runtime's 32-byte shadow caster binding does not take (doa2u_runtime: stream inside the resource), so the
  // native 12-byte caster drew those copies and the shadow broke into flickering wedges (seen in the game 2026-12-15).
  if (textured_shadows) return;
  const auto& main = map.groups[0].items;
  const auto main_flag = [&](uint32_t code) {
    for (const auto& [c, id] : main) {
      if (c != code || id >= geo.size()) continue;
      for (const auto& dc : geo[id].decls)
        if (dc.head[8] == 1) return true;
    }
    return false;
  };
  struct Want {
    bool in2 = false, in4 = false, flag = false;
  };
  std::map<uint32_t, Want> copies;
  for (size_t gi = 1; gi < map.groups.size(); ++gi) {
    const auto& g = map.groups[gi];
    if (!IsMarker(g, 2) && !IsMarker(g, 4)) continue;
    for (const auto& [code, id] : g.items) {
      object(id);
      Want& w = copies[id];
      (g.value == 2 ? w.in2 : w.in4) = true;
      w.flag = w.flag || main_flag(code);
    }
  }
  for (const auto& [id, w] : copies) {
    tpr::ObjGeo edited = geo[id];
    bool changed = false;
    for (auto& dc : edited.decls) {
      const uint32_t h6 = (w.in4 && !w.in2) ? 0u : dc.head[6], h8 = w.flag ? 1u : 0u;
      changed = changed || h6 != dc.head[6] || h8 != dc.head[8];
      dc.head[6] = h6;
      dc.head[8] = h8;
    }
    if (!changed) continue;
    // The object's bytes as the file holds them must be what Build writes for it, so the two builds differ only in the
    // changed words; otherwise the offsets below would not be the file's.
    const uint64_t o = h.table[id];
    const Bytes before = geo[id].Build(), after = edited.Build();
    if (before.size() != after.size() || o > blob.size() || before.size() > blob.size() - o ||
        !std::equal(before.begin(), before.end(), blob.begin() + int64_t(o)))
      Refuse("object " + std::to_string(id) + " does not rebuild byte for byte");
    for (size_t i = 0; i < before.size();) {
      if (before[i] == after[i]) {
        ++i;
        continue;
      }
      size_t j = i;
      while (j < before.size() && before[j] != after[j]) ++j;
      ByteEdit e;
      e.offset = blob_at + o + i;
      e.was.assign(before.begin() + int64_t(i), before.begin() + int64_t(j));
      e.now.assign(after.begin() + int64_t(i), after.begin() + int64_t(j));
      out->tpr.push_back(std::move(e));
      i = j;
    }
    ++out->copies_flagged;
  }
  std::sort(out->tpr.begin(), out->tpr.end(), [](const ByteEdit& a, const ByteEdit& b) { return a.offset < b.offset; });
}

}  // namespace

bool Plan(const afs::Source& tpr_src, const afs::Source& cat_src, Fix* out, std::string* why) {
  if (!out) return false;
  *out = Fix{};
  try {
    PlanOrThrow(tpr_src, cat_src, out);
    return true;
  } catch (const std::bad_alloc&) {
    if (why) *why = "out of memory";
  } catch (const std::exception& e) {
    if (why) *why = e.what();
  } catch (...) {
    if (why) *why = "unexpected non-standard exception";
  }
  *out = Fix{};
  return false;
}

bool EditedSource::Read(uint64_t offset, void* dst, size_t n) const {
  if (!base_->Read(offset, dst, n)) return false;
  auto* d = static_cast<uint8_t*>(dst);
  for (const ByteEdit& e : edits_) {
    const uint64_t a = std::max(offset, e.offset), b = std::min(offset + n, e.offset + e.now.size());
    for (uint64_t p = a; p < b; ++p) d[p - offset] = e.now[size_t(p - e.offset)];
  }
  return true;
}

Summary FixLoaded(library::Loaded* loaded) {
  Summary s;
  if (!loaded) return s;
  using Ptr = std::shared_ptr<const afs::Source>;
  // Keyed by the sources as loaded: a file named by several entries is one held source, planned once.
  std::map<const afs::Source*, Ptr> served;  // original source -> the one to serve
  std::set<std::pair<const afs::Source*, const afs::Source*>> planned;
  std::vector<Ptr> keep;  // every source planned stays alive here, so no key above can name a later allocation
  const auto fix = [&](Ptr* t, Ptr* c, const std::string& label) {
    if (!*t || !*c) return;
    if (planned.insert({t->get(), c->get()}).second && !served.count(t->get()) && !served.count(c->get())) {
      ++s.models;
      keep.push_back(*t);
      keep.push_back(*c);
      Fix f;
      std::string why;
      if (!Plan(**t, **c, &f, &why)) {
        s.refused.push_back(label + ": " + why);
      } else {
        s.reflections_added += f.reflection_added ? 1 : 0;
        s.flags_fixed += f.copies_flagged;
        if (!f.tpr.empty()) {
          std::vector<std::pair<uint64_t, Bytes>> was;
          for (const ByteEdit& e : f.tpr) was.emplace_back(e.offset, e.was);
          s.edited_models.emplace_back((*t)->size(), std::move(was));
          served[t->get()] = std::make_shared<EditedSource>(*t, std::move(f.tpr));
        }
        if (!f.cat.empty()) served[c->get()] = std::make_shared<afs::MemorySource>(std::move(f.cat));
      }
    }
    if (const auto it = served.find(t->get()); it != served.end()) *t = it->second;
    if (const auto it = served.find(c->get()); it != served.end()) *c = it->second;
  };
  for (library::Checked& k : loaded->costumes) {
    const std::string label = k.costume.source + "/" + k.costume.label;
    fix(&k.body_tpr, &k.body_cat, label);
    fix(&k.part_tpr, &k.part_cat, label + " (head)");
  }
  for (library::CheckedOutfit& o : loaded->outfits) {
    const std::string label = o.outfit.source + "/" + o.outfit.label;
    for (library::HeldPair& p : o.bodies) fix(&p.tpr, &p.cat, label);
    for (library::HeldPair& p : o.parts) fix(&p.tpr, &p.cat, label + " (part)");
  }
  return s;
}

}  // namespace doa4::model_copies
