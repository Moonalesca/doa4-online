// Rung 2's owner table (rb_owner_table.h; plan T19 Step 6b, ledger A12, R430 (1)). Pure, standard C++ only.
#include "rb_owner_table.h"

#include <algorithm>
#include <cstdio>

namespace doa4::rb::owner {
namespace {

// \s of the table's regular expression (Python's bytes \s; the C locale's isspace).
bool IsSpace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r'; }

int HexValue(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  return -1;
}

// Reads 1..max hex digits at line[*at], stopping at the first non-hex character; false when none.
bool ReadHex(std::string_view line, size_t* at, size_t max_digits, uint32_t* out) {
  uint32_t v = 0;
  size_t n = 0;
  while (*at + n < line.size() && n < max_digits && HexValue(line[*at + n]) >= 0) {
    v = (v << 4) | uint32_t(HexValue(line[*at + n]));
    ++n;
  }
  if (n == 0) return false;
  *at += n;
  *out = v;
  return true;
}

// The regular expression ^([0-9A-Fa-f]{8}) ([0-9A-Fa-f]{1,8}) (\S+) \| (.*) \| (.*)$ by hand ('.' matches every
// byte: the line holds no LF).
bool MatchLine(std::string_view line, uint32_t* address, uint32_t* length, std::string* owner) {
  size_t at = 0;
  if (line.size() < 9) return false;
  for (size_t i = 0; i < 8; ++i)
    if (HexValue(line[i]) < 0) return false;
  ReadHex(line, &at, 8, address);
  if (at != 8 || line[at] != ' ') return false;
  ++at;
  if (!ReadHex(line, &at, 8, length)) return false;
  if (at >= line.size() || line[at] != ' ') return false;  // a 9th hex digit, or the line's end
  ++at;
  const size_t owner_at = at;
  while (at < line.size() && !IsSpace(line[at])) ++at;
  if (at == owner_at) return false;
  *owner = std::string(line.substr(owner_at, at - owner_at));
  if (line.substr(at, 3) != " | ") return false;
  at += 3;
  // (.*) \| (.*): the rest holds " | " somewhere
  return line.substr(at).find(" | ") != std::string_view::npos;
}

std::string LineWhy(size_t n, const char* what) { return "line " + std::to_string(n) + ": " + what; }

}  // namespace

OwnerTable ParseOwnerTable(std::string_view text, uint32_t data_lo, uint32_t data_hi) {
  OwnerTable t;
  std::vector<size_t> lines;  // the file line of each accepted entry
  size_t start = 0, n = 0;
  while (start <= text.size()) {
    size_t end = text.find('\n', start);
    if (end == std::string_view::npos) end = text.size();
    std::string_view line = text.substr(start, end - start);
    ++n;
    start = end + 1;
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    size_t first = 0;
    while (first < line.size() && IsSpace(line[first])) ++first;
    if (first == line.size() || line[first] == '#') {
      if (end == text.size()) break;
      continue;
    }
    Entry e;
    if (!MatchLine(line, &e.address, &e.length, &e.owner)) {
      t.why = LineWhy(n, "malformed");
    } else if (e.address % 4 != 0) {
      t.why = LineWhy(n, "address not 4-aligned");
    } else if (e.length % 4 != 0) {
      t.why = LineWhy(n, "length not a multiple of 4");
    } else if (e.length < kMinLength || e.length > kMaxLength) {
      t.why = LineWhy(n, "length out of range");
    } else if (e.address < data_lo || uint64_t(e.address) + e.length > data_hi) {
      t.why = LineWhy(n, "outside the swept range");
    } else {
      for (size_t i = 0; i < t.entries.size(); ++i) {
        const Entry& o = t.entries[i];
        if (uint64_t(e.address) < uint64_t(o.address) + o.length && uint64_t(o.address) < uint64_t(e.address) + e.length) {
          t.why = "line " + std::to_string(n) + ": overlaps line " + std::to_string(lines[i]);
          break;
        }
      }
      if (t.why.empty() && t.entries.size() >= kMaxEntries) t.why = "more than 64 entries";
    }
    if (!t.why.empty()) {
      t.entries.clear();
      t.hash = kFnvOffset;
      return t;
    }
    t.entries.push_back(std::move(e));
    lines.push_back(n);
    if (end == text.size()) break;
  }
  t.ok = true;
  t.hash = TableHash(t.entries);
  return t;
}

uint64_t TableHash(const std::vector<Entry>& entries) {
  uint64_t h = kFnvOffset;
  for (const Entry& e : entries) {
    char buf[32];
    const int len = std::snprintf(buf, sizeof buf, "%08X %X\n", unsigned(e.address), unsigned(e.length));
    for (int i = 0; i < len; ++i) {
      h ^= uint8_t(buf[i]);
      h *= kFnvPrime;
    }
  }
  return h;
}

namespace {
void PutLe32(std::string* s, uint32_t v) {
  for (int i = 0; i < 4; ++i) s->push_back(char(uint8_t(v >> (8 * i))));
}
}  // namespace

std::string OwnerWordsHeader(const std::vector<Entry>& entries) {
  std::string s(kWordsMagic, 8);
  PutLe32(&s, uint32_t(entries.size()));
  for (const Entry& e : entries) {
    PutLe32(&s, e.address);
    PutLe32(&s, e.length);
  }
  return s;
}

std::vector<std::pair<uint32_t, uint32_t>> TableRanges(const std::vector<Entry>& entries) {
  std::vector<std::pair<uint32_t, uint32_t>> out;
  out.reserve(entries.size());
  for (const Entry& e : entries) out.emplace_back(e.address, e.length);
  return out;
}

const std::vector<Entry>& AuditedRollbackEntries() {
  static const std::vector<Entry> kEntries = {
      {0x82B92AD8u, 0x200u, "audio"},
      {0x82FC9398u, 4u, "cri"},
      {0x830ADD00u, 8u, "audio"},
      {0x830ADD14u, 8u, "audio"},
      {0x830ADD28u, 8u, "audio"},
      {0x830ADD3Cu, 8u, "audio"},
      {0x830ADD50u, 8u, "audio"},
      {0x830ADD64u, 8u, "audio"},
      {0x830ADD78u, 8u, "audio"},
      {0x830C5A30u, 4u, "d3d"},
      {0x830C5A74u, 4u, "d3d"},
      {0x830C5BFCu, 4u, "d3d"},
      {0x830C6144u, 4u, "d3d"},
      {0x830CA240u, 0x200u, "audio"},
      {0x8310DDECu, 4u, "d3d"},
      {0x8310DE00u, 4u, "d3d"},
      {0x8319F9D0u, 0x230u, "audio"},
      {0x8319FC64u, 4u, "d3d"},
      {0x8319FC7Cu, 4u, "d3d"},
      {0x831A2D80u, 0x280u, "audio"},
      {0x831A3000u, 0x1000u, "audio"},
      {0x831A4000u, 0xEB0u, "audio"},
      {0x831A4EC4u, 8u, "audio"},
      {0x8357A140u, 4u, "d3d"},
      {0x8357A960u, 8u, "d3d"},
      {0x8357A968u, 4u, "d3d"},
      {0x83595408u, 4u, "cri"},
      {0x83595410u, 4u, "cri"},
      {0x83595418u, 4u, "cri"},
      {0x835A2570u, 4u, "cri"},
      {0x835A25F8u, 4u, "cri"},
      {0x835A500Cu, 8u, "crt"},
  };
  return kEntries;
}

std::vector<std::pair<uint32_t, uint32_t>> AuditedRollbackRanges() {
  return TableRanges(AuditedRollbackEntries());
}

bool ZeroStaticD3dResourceFences(const uint8_t* raw, size_t len, std::vector<uint8_t>* scratch, bool in_scratch) {
  if (!raw || !scratch || len < 16) return in_scratch;
  const uint8_t* p = in_scratch ? scratch->data() : raw;
  auto rd32 = [](const uint8_t* b, size_t off) -> uint32_t {
    return (uint32_t(b[off]) << 24) | (uint32_t(b[off + 1]) << 16) | (uint32_t(b[off + 2]) << 8) | uint32_t(b[off + 3]);
  };
  for (size_t off = 4; off + 12 <= len; off += 4) {
    if (rd32(p, off + 4) != 0xFFFF0000u) continue;
    const uint32_t common = rd32(p, off - 4);
    // Allow D3DCOMMON_CPU_CACHED_MEMORY (0x40000000, e.g. Alpha-152 static 32x32 D3DTextures at
    // 0x830C5D18..0x830C6037) and D3DCOMMON_D3DCREATED (0x80000000), while rejecting arbitrary
    // non-flag bits in 0x3FF00000.
    if ((common & 0x3FF00000u) != 0u) continue;
    const uint32_t rtype = (common >> 16) & 0xFu;
    if (rtype < 1 || rtype > 4 || (common & 0xFFFFu) != 1u) continue;
    const uint32_t word_c = rd32(p, off + 8);
    if (word_c != 0xFFFF0000u) {
      // Xbox 360 D3DVertexBuffer (type 1, 20 bytes) stores GPUVERTEX_FETCH_CONSTANT dword[0] at +0x0C
      // (low 2 bits == 3 = GPUCONSTANTTYPE_VERTEX, non-zero physical address in upper 16 bits; e.g. 0x83457870).
      // Xbox 360 D3DIndexBuffer (type 2, 20 bytes) stores an aligned non-zero buffer Address at +0x0C
      // (even address with non-zero upper 16 bits; e.g. Savannah Safari 0x8351686C..0x83516A04).
      const bool valid_vb = (rtype == 1u) && (word_c & 3u) == 3u && (word_c & 0xFFFF0000u) != 0u;
      const bool valid_ib = (rtype == 2u) && (word_c & 1u) == 0u && (word_c & 0xFFFF0000u) != 0u;
      if (!valid_vb && !valid_ib) continue;
    }
    if (rd32(p, off) == 0u) continue;
    if (!in_scratch) {
      scratch->assign(raw, raw + len);
      in_scratch = true;
      p = scratch->data();
    }
    (*scratch)[off] = 0;
    (*scratch)[off + 1] = 0;
    (*scratch)[off + 2] = 0;
    (*scratch)[off + 3] = 0;
  }
  return in_scratch;
}

const std::vector<uint32_t>& StaticRbD3dSurfaceSlots() {
  // Direct callers of sub_82751AF0 / sub_827517E8 / sub_8274E6B0 plus cached bound VS/PS in g_gfx_ShaderStateCache
  // that store process-heap D3D pointers in .data (all wrapper callers sub_823074E0 / sub_823B8A70 / sub_8242A6A0 /
  // sub_8242A700 / sub_82459F48 / sub_8245A0B0 / sub_824750B8 record their exact .data slots dynamically).
  // Must remain strictly sorted ascending.
  static const std::vector<uint32_t> kSlots = {
      0x82E6EC2Cu, 0x82E6EC44u,  // sub_8245A2B0 -> gfx_RenderTargetObj_SetDescWithSecond (0x82E6EC14 +0x18, +0x30)
      0x82E6ECA8u, 0x82E6ECACu,  // sub_824601B0 (+0x18, +0x1C)
      0x82E6EE28u, 0x82E6EE2Cu,  // sub_82473CF8 (+0x18, +0x1C)
      0x82E6EEA0u, 0x82E6EEA4u,  // sub_824759C8 (+0x10, +0x14)
      0x82E76248u, 0x82E7624Cu,  // sub_824F4CE8 (+0x30, +0x34)
      0x82F527A0u,               // sub_82714890 -> gfx_RenderTargetObj_SetDesc (0x82F52788 +0x18; Seaside Market Beach)
      0x82F527C8u, 0x82F527E8u,  // sub_827160F8 -> gfx_RenderTargetObj_SetDesc (0x82F527B0/+0x18, 0x82F527D0/+0x18)
      0x82F52DC4u,               // sub_8276FD78 / sub_8276FE60 -> gfx_RenderTargetObj_SetDesc (0x82F52DAC +0x18)
      0x8315B084u, 0x8315B944u, 0x8315B9B8u, 0x8315B9BCu,  // sub_825ACAA0 (VS/PS)
      0x831735A4u, 0x83178294u,  // sub_82648178 (VS/PS)
      0x8317A89Cu, 0x8317AC0Cu,  // sub_8265A318 (VS/PS)
      0x8317EE8Cu, 0x8317FC88u,  // sub_82692178 (D3DSurface* x2)
      0x8319F4CCu,               // sub_8276E548 (PS)
      0x8319FC00u, 0x8319FC04u, 0x8319FC08u, 0x8319FC0Cu, 0x8319FC10u,  // sub_8276E548 (PS)
      0x8319FC44u, 0x8319FC48u, 0x8319FC4Cu,                            // sub_8276E548 (VS)
      0x831A6110u, 0x831A6114u, 0x831A6118u, 0x831A611Cu, 0x831A6120u,  // sub_82456568 (filter VS)
      0x831A6124u, 0x831A6128u, 0x831A612Cu, 0x831A6130u, 0x831A6134u,  // sub_82456568 (filter VS/PS)
      0x831A67ACu, 0x831A67B0u,  // sub_825ADD48 (VS/PS)
      0x831A68F4u, 0x831A68F8u,  // sub_825CD398 (VS/PS)
      0x831A6B64u,               // sub_825D9FD8 (VS)
      0x831A71C4u, 0x831A71C8u, 0x831A71CCu, 0x831A71D0u, 0x831A71D4u, 0x831A71D8u,  // sub_826B5308 (VS/PS)
      0x831A7914u, 0x831A791Cu,  // sub_827160F8 planar-reflection water VS/PS (patched via doa4_water_reflection_edge_hooks)
      0x831A79D8u, 0x831A79DCu, 0x831A79E0u,  // sub_82685E70 / sub_82595268 (VS/PS)
      0x831A7AB8u,               // sub_82765790 (D3DSurface*)
      0x8342DA48u, 0x8342DA4Cu,  // sub_8258EBE0 Stage 0x0C slot 0 (0x83421E70 + 0xBBD8 / +0xBBDC)
      0x83439878u, 0x8343987Cu,  // sub_8258EBE0 Stage 0x0C slot 1 (0x8342DCA0 + 0xBBD8 / +0xBBDC)
      0x8357B27Cu, 0x8357B280u,  // g_gfx_ShaderStateCache cached bound VS/PS (sub_827686A0 / sub_824511C0 / sub_82451438)
  };
  return kSlots;
}

bool CanonicalizeTrackedD3dSlots(uint32_t block_lo, const uint8_t* raw, size_t len,
                                 const std::vector<std::pair<uint32_t, uint32_t>>& ptr_map,
                                 const std::vector<uint32_t>& extra_slots, std::vector<uint8_t>* scratch,
                                 bool in_scratch) {
  if (!raw || !scratch || len < 4 || ptr_map.empty()) return in_scratch;
  const uint64_t block_hi = uint64_t(block_lo) + len;
  const uint32_t ptr_lo = ptr_map.front().first;
  const uint32_t ptr_span = ptr_map.back().first - ptr_lo;
  const uint8_t* p = in_scratch ? scratch->data() : raw;

  auto apply_list = [&](const std::vector<uint32_t>& slots) {
    auto it = std::lower_bound(slots.begin(), slots.end(), block_lo);
    for (; it != slots.end() && uint64_t(*it) + 4 <= block_hi; ++it) {
      const size_t off = size_t(*it - block_lo);
      if ((off & 3u) != 0) continue;
      const uint32_t w = (uint32_t(p[off]) << 24) | (uint32_t(p[off + 1]) << 16) | (uint32_t(p[off + 2]) << 8) |
                         uint32_t(p[off + 3]);
      if (w - ptr_lo > ptr_span) continue;
      auto pit = std::lower_bound(ptr_map.begin(), ptr_map.end(), w,
                                  [](const auto& kv, uint32_t v) { return kv.first < v; });
      if (pit == ptr_map.end() || pit->first != w) continue;
      if (!in_scratch) {
        scratch->assign(raw, raw + len);
        in_scratch = true;
        p = scratch->data();
      }
      const uint32_t c = pit->second;
      (*scratch)[off] = uint8_t(c >> 24);
      (*scratch)[off + 1] = uint8_t(c >> 16);
      (*scratch)[off + 2] = uint8_t(c >> 8);
      (*scratch)[off + 3] = uint8_t(c);
    }
  };

  apply_list(StaticRbD3dSurfaceSlots());
  if (!extra_slots.empty()) apply_list(extra_slots);
  return in_scratch;
}

}  // namespace doa4::rb::owner
