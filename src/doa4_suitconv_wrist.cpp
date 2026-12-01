// Suit converter (X040): the wrist fixes. See doa4_suitconv_wrist.h.
// T1: a port of patch() in oracle_040/scripts_snapshot/fixes_w/wrist_twist_w.py (W below); W:n = that file's line n.

#include "doa4_suitconv_fp.h"

#include "doa4_suitconv_wrist.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <map>
#include <utility>

#include "doa4_suitconv_be.h"
#include "doa4_suitconv_core.h"
#include "doa4_suitconv_num.h"
#include "doa4_suitconv_tpr.h"

namespace doa4::suitconv::wrist {

void Pass(const SuitFix& fix, std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat) {
  (void)fix;
  (void)tpr;
  (void)cat;
}

namespace {

using Bytes = std::vector<uint8_t>;

// A refusal: patch() would raise (assert, KeyError, IndexError) or the layout is not the expected one.
struct Refuse {
  std::string why;
};
[[noreturn]] void No(std::string why) { throw Refuse{std::move(why)}; }

struct SideCodes {
  uint8_t fa, hd, ua, nb;  // forearm, hand, upper arm, new bone (W:22 SIDES)
};
constexpr SideCodes kSides[2] = {{0x04, 0x05, 0x08, 0x20}, {0x0A, 0x0B, 0x0E, 0x21}};

std::string Hex2(unsigned v) {
  char b[8];
  std::snprintf(b, sizeof b, "0x%02x", v);
  return b;
}
std::string Code(unsigned v) {
  char b[12];
  std::snprintf(b, sizeof b, "0x%04x", v);
  return b;
}
const char* Name(T1Layout l) { return l == T1Layout::kA ? "A" : "B"; }

// cat_stream (W:25-42) and code_obj (W:46-51): code -> (object id, stream offset), first occurrence wins. The directory
// at u32(c, 4) is read in 8-byte records while one fits, up to a record whose first byte is 0; the LAST type-2 record
// gives the stream; entries are (c[p] >> 6) + 1 bytes up to a 0 byte. Bounds-checked: a stream that runs past the end
// is a refusal (Python raises IndexError there).
std::map<unsigned, std::pair<uint8_t, size_t>> CodeObj(std::span<const uint8_t> c) {
  if (c.size() < 8) No("no type-2 map in the .cat");
  const be::Reader r(c);
  const uint64_t d = r.U32(4);
  std::optional<uint64_t> off;
  for (uint64_t q = d; q + 8 <= c.size(); q += 8) {
    if (c[size_t(q)] == 0) break;
    if (c[size_t(q + 2)] == 2) off = r.U32(int64_t(q + 4));
  }
  if (!off) No("no type-2 map in the .cat");
  std::map<unsigned, std::pair<uint8_t, size_t>> m;
  uint64_t p = *off;
  for (;;) {
    if (p >= c.size()) No("type-2 map runs past the end of the .cat");
    if (c[size_t(p)] == 0) break;
    const uint64_t n = (c[size_t(p)] >> 6) + 1;
    if (p + n > c.size()) No("type-2 map runs past the end of the .cat");
    if (n == 3 && (c[size_t(p)] == 0x90 || c[size_t(p)] == 0x91))
      m.emplace((unsigned(c[size_t(p)]) << 8) | c[size_t(p + 1)], std::pair{c[size_t(p + 2)], size_t(p)});
    p += n;
  }
  return m;
}

// W:81-87, one side: A when 90 fa is drawn (and 91 nb is not: W:82), else B when 91 nb is drawn, else refused (W:87
// KeyError).
T1Layout SideLayout(const std::map<unsigned, std::pair<uint8_t, size_t>>& co, const SideCodes& sd) {
  const bool a = co.count(0x9000u | sd.fa) != 0, b = co.count(0x9100u | sd.nb) != 0;
  const std::string side = "side " + Hex2(sd.fa) + ": ";
  if (a && b) No(side + "both layouts (90 " + Hex2(sd.fa).substr(2) + " and 91 " + Hex2(sd.nb).substr(2) + ")");
  if (a) return T1Layout::kA;
  if (b) return T1Layout::kB;
  No(side + "neither layout (no 90 " + Hex2(sd.fa).substr(2) + ", no 91 " + Hex2(sd.nb).substr(2) + ")");
}

using V3 = std::array<double, 3>;

// patch() itself. Throws Refuse; reads past a buffer are ConvertError from be::Reader / the tpr port (caught by the
// caller as a refusal).
void Patch(Bytes& tb, Bytes& cb, T1Layout expect, std::string* log) {
  Bytes cat = cb;
  const auto co = CodeObj(cat);
  T1Layout lay[2];
  for (int i = 0; i < 2; ++i) {
    lay[i] = SideLayout(co, kSides[i]);
    if (lay[i] != expect)
      No("side " + Hex2(kSides[i].fa) + ": layout " + Name(lay[i]) + ", the fix table says " + Name(expect));
  }
  auto get = [&](unsigned code) -> std::pair<uint8_t, size_t> {  // code_obj[code] (KeyError)
    const auto it = co.find(code);
    if (it == co.end()) No("missing code " + Code(code));
    return it->second;
  };

  // W:52-67
  tpr::Xpr x = tpr::Xpr::Parse(tb);
  if (x.Build(1) != tb) No("tpr round trip");
  const auto u = x.OfType(tpr::MakeFourcc("USER"));
  if (u.size() < 4) No("fewer than 4 USER blobs");
  const Bytes gb = x.res[u[1]].blob, ib = x.res[u[2]].blob;
  std::vector<tpr::ObjGeo> geo = tpr::ParseMdlGeo(gb);
  std::vector<tpr::ObjInfo> info = tpr::ParseMdlInfo(ib);
  if (tpr::BuildMdlGeo(geo) != gb || tpr::BuildMdlInfo(info) != ib) No("MdlGeo/MdlInfo round trip");
  const std::vector<tpr::Node> hie = tpr::ParseHie(x.res[u[3]].blob);
  const std::vector<std::vector<double>> W = tpr::WorldMats(hie);
  std::map<int64_t, size_t> id2n;
  for (size_t i = 0; i < hie.size(); ++i) id2n[hie[i].id] = i;  // a dict comprehension: the last index wins
  const auto vb_res = x.OfType(tpr::MakeFourcc("VBUF"));
  Bytes data = x.data;
  std::map<uint32_t, std::vector<size_t>> uses;
  for (size_t o = 0; o < geo.size(); ++o)
    for (const tpr::Decl& dc : geo[o].decls) uses[dc.Vb()].push_back(o);

  auto trans = [&](size_t o) -> V3 {  // W[id2n[o]][12:15]
    const auto it = id2n.find(int64_t(o));
    if (it == id2n.end()) No("no node with id " + std::to_string(o));
    const std::vector<double>& m = W[it->second];
    if (m.size() < 15) No("node matrix shorter than 15");
    return {m[12], m[13], m[14]};
  };
  auto vres = [&](uint32_t vb) -> tpr::Res& {
    if (vb >= vb_res.size()) No("vertex buffer index out of range");
    return x.res[vb_res[vb]];
  };
  auto obj = [&](size_t o) -> size_t {
    if (o >= geo.size() || o >= info.size()) No("object " + std::to_string(o) + " out of range");
    return o;
  };
  // W:69-78 verts(o): each decl's position element (the last of elems[:-1] with e[0] == 0 and (e[4], e[5]) == (0, 0)),
  // decoded and moved by the object's node translation (plain double adds).
  auto verts = [&](size_t o) {
    std::vector<V3> out;
    for (const tpr::Decl& dc : geo[obj(o)].decls) {
      const tpr::DeclElem* pos = nullptr;
      for (size_t i = 0; i + 1 < dc.elems.size(); ++i) {
        const tpr::DeclElem& e = dc.elems[i];
        if (e.a == 0 && e.e == 0 && e.f == 0) pos = &e;
      }
      const uint32_t base = tpr::BufSpan(vres(dc.Vb()).blob).first;
      const V3 tt = trans(o);
      for (uint32_t j = 0; j < dc.head[5]; ++j) {
        if (!pos) No("decl without a position element");
        const tpr::ElemValue p =
            tpr::DecodeElem(data, int64_t(base) + int64_t(j) * int64_t(dc.Stride()) + int64_t(pos->b), pos->c);
        if (p.n < 3) No("position element with fewer than 3 values");
        out.push_back({p.v[0] + tt[0], p.v[1] + tt[1], p.v[2] + tt[2]});
      }
    }
    return out;
  };
  // min over q of norm(p - q) (np.linalg.norm(..., axis=2).min(1)): sqrt of numpy's last-axis sum of the squares. A
  // NaN distance makes the minimum NaN (numpy's min propagates it), which is never < 1e-4.
  auto near = [](const V3& p, const std::vector<V3>& qs) {
    bool any = false, nan = false;
    double best = 0;
    for (const V3& q : qs) {
      const double d0 = p[0] - q[0], d1 = p[1] - q[1], d2 = p[2] - q[2];
      const double sq[3] = {d0 * d0, d1 * d1, d2 * d2};
      const double d = std::sqrt(num::NpSumLastAxis(sq));
      if (std::isnan(d)) nan = true;
      if (!any || d < best) best = d;
      any = true;
    }
    return any && !nan && best < 1e-4;
  };

  std::string summary;
  for (int si = 0; si < 2; ++si) {
    const SideCodes& sd = kSides[si];
    const std::string side = "side " + Hex2(sd.fa) + ": ";
    // W:81-96
    const auto [o_fa, p_fa] = get(lay[si] == T1Layout::kA ? 0x9000u | sd.fa : 0x9100u | sd.nb);
    const size_t o_hd = get(0x9000u | sd.hd).first, o_ua = get(0x9000u | sd.ua).first;
    const size_t o_el = get(0x9100u | sd.fa).first, o_bd = get(0x9100u | sd.hd).first;
    if (p_fa + 3 > cat.size()) No(side + "cat op mismatch");
    if (lay[si] == T1Layout::kA) {
      if (cat[p_fa] != 0x90 || cat[p_fa + 1] != sd.fa || cat[p_fa + 2] != o_fa) No(side + "cat op mismatch");
      cat[p_fa] = 0x91;
      cat[p_fa + 1] = sd.nb;
    } else if (cat[p_fa] != 0x91 || cat[p_fa + 1] != sd.nb || cat[p_fa + 2] != o_fa) {
      No(side + "cat op mismatch");
    }
    // W:97-101
    if (!info[obj(o_fa)].palette.empty()) No(side + "forearm already skinned");
    const std::vector<V3> P = verts(o_fa), Pe = verts(o_el), Pb = verts(o_bd);
    const V3 o4 = trans(o_fa), o5 = trans(o_hd);
    // W:102-105: ax = o5 - o4; L = norm(ax) (no axis: dot then sqrt, numpy's OpenBLAS ddot = NpDotFused); ax /= L;
    // s = (P - o4) @ ax / L, the 3-term dot plain left to right (CENSUS row 2: plain allowed, 0 bytes at one ulp).
    V3 ax = {o5[0] - o4[0], o5[1] - o4[1], o5[2] - o4[2]};
    const double L = std::sqrt(num::NpDotFused(ax.data(), ax.data(), 3));
    for (double& a : ax) a = a / L;
    std::vector<double> s(P.size());
    for (size_t i = 0; i < P.size(); ++i) {
      const double d0 = P[i][0] - o4[0], d1 = P[i][1] - o4[1], d2 = P[i][2] - o4[2];
      s[i] = (((d0 * ax[0]) + (d1 * ax[1])) + (d2 * ax[2])) / L;
      if (std::isnan(s[i])) No(side + "NaN along the forearm axis");
    }
    // W:106-109
    std::vector<char> ring_e(P.size()), ring_b(P.size());
    size_t ne = 0, nb = 0;
    for (size_t i = 0; i < P.size(); ++i) {
      ring_e[i] = near(P[i], Pe);
      ring_b[i] = near(P[i], Pb);
      ne += ring_e[i] != 0;
      nb += ring_b[i] != 0;
    }
    if (ne < 20 || nb < 20)
      No(side + "ring counts " + std::to_string(ne) + "/" + std::to_string(nb) + " (elbow/band), each must be >= 20");
    // W:110-115
    double s0 = 0, s1 = 0;
    bool f0 = false, f1 = false;
    for (size_t i = 0; i < P.size(); ++i) {
      if (ring_e[i] && (!f0 || s[i] > s0)) s0 = s[i], f0 = true;
      if (ring_b[i] && (!f1 || s[i] < s1)) s1 = s[i], f1 = true;
    }
    if (!(s0 < s1)) No(side + "elbow ring is not before the band ring (s0 >= s1)");
    const double span = s1 - s0;
    std::vector<double> w1(P.size());
    for (size_t i = 0; i < P.size(); ++i) {
      const double t = (s[i] - s0) / span;
      // np.clip(t, 0, 1) as numpy 1.26.3 gives it (interpreter E, X040 Task 3 fix 1): every t <= 0, -0.0 included, is +0.0;
      // above 1 is 1.0; t in (0, 1] is kept. (t is never NaN: a NaN s is refused above, and s1 - s0 > 0.) The plain dot
      // above gives s = -0.0 where numpy's matmul gives +0.0 (a vertex at the bone, three -0.0 products: numpy's sum starts
      // at +0.0); the sign of a zero s reaches the output only through t here, so this clip makes the bytes equal.
      w1[i] = t <= 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
    }
    for (size_t i = 0; i < P.size(); ++i)
      if (ring_e[i]) w1[i] = 0.0;
    for (size_t i = 0; i < P.size(); ++i)
      if (ring_b[i]) w1[i] = 1.0;
    // W:116-136
    size_t k = 0;
    const uint32_t f2 = *tpr::DtByName("F2");
    for (tpr::Decl& dc : geo[o_fa].decls) {
      const auto& us = uses[dc.Vb()];
      if (!(us.size() == 1 && us[0] == o_fa)) No(side + "shared vertex buffer");
      for (const tpr::DeclElem& e : dc.elems)
        if (e.a == 0 && e.e == 1) No(side + "weights already present");
      tpr::Res& res = vres(dc.Vb());
      const Bytes desc = res.blob;
      const auto [base, size] = tpr::BufSpan(desc);
      const uint64_t n = dc.head[5], st = dc.Stride();
      if (uint64_t(size) < n * st) No(side + "vertex buffer smaller than n * stride");
      if (uint64_t(base) + n * st > data.size()) No(side + "vertex buffer past the data section");
      Bytes nv;
      nv.reserve(size_t(n * (st + 8)));
      for (uint64_t j = 0; j < n; ++j) {
        if (k + j >= w1.size()) No(side + "vertex count mismatch");
        const double ww = w1[size_t(k + j)];
        nv.insert(nv.end(), data.begin() + ptrdiff_t(base + j * st), data.begin() + ptrdiff_t(base + (j + 1) * st));
        for (const double v : {1.0 - ww, ww}) {  // struct.pack('>2f', 1.0 - ww, ww)
          const uint32_t b = std::bit_cast<uint32_t>(num::PackF32(v));
          nv.insert(nv.end(), {uint8_t(b >> 24), uint8_t(b >> 16), uint8_t(b >> 8), uint8_t(b)});
        }
      }
      k += n;
      const uint64_t nb_base = (uint64_t(data.size()) + 0xFFF) & ~uint64_t(0xFFF);
      data.resize(size_t(nb_base), 0);
      data.insert(data.end(), nv.begin(), nv.end());
      data.resize(size_t((uint64_t(data.size()) + 0xFFF) & ~uint64_t(0xFFF)), 0);
      // tpr.buf_set(desc, nb_base, len(nv) + (-len(nv)) % 4)
      const uint64_t nsize = nv.size() + (4 - nv.size() % 4) % 4;
      if (desc.size() < 8) No(side + "vertex buffer descriptor too short");
      const be::Reader rd(desc);
      const uint32_t w0 = rd.U32(int64_t(desc.size()) - 8), w1d = rd.U32(int64_t(desc.size()) - 4);
      const uint64_t nw0 = uint64_t(w0 & 3) | nb_base, nw1 = uint64_t(w1d & 3) | nsize;
      if (nb_base % 4 != 0 || nsize % 4 != 0 || nw0 > 0xFFFFFFFFull || nw1 > 0xFFFFFFFFull)
        No(side + "vertex buffer address does not fit");
      Bytes nd(desc.begin(), desc.end() - 8);
      for (const uint64_t w : {nw0, nw1})
        nd.insert(nd.end(), {uint8_t(w >> 24), uint8_t(w >> 16), uint8_t(w >> 8), uint8_t(w)});
      res.blob = std::move(nd);
      // the F2 weights element before the end element; the decl's stride + 8
      if (dc.elems.back().a != 0xFF) No(side + "end element is not 0xFF");
      if (st > 0xFFFF || st + 8 > 0xFFFFFFFFull) No(side + "stride does not fit");
      const tpr::DeclElem end = dc.elems.back();
      dc.elems.back() = tpr::DeclElem{0, uint16_t(st), f2, 0, 1, 0, 0};
      dc.elems.push_back(end);
      if (dc.tails.empty() || dc.tails[0].size() < 8) No(side + "decl tail too short");
      const uint32_t vb = dc.Vb(), ns = uint32_t(st + 8);
      Bytes t0 = {uint8_t(vb >> 24), uint8_t(vb >> 16), uint8_t(vb >> 8), uint8_t(vb),
                  uint8_t(ns >> 24), uint8_t(ns >> 16), uint8_t(ns >> 8), uint8_t(ns)};
      t0.insert(t0.end(), dc.tails[0].begin() + 8, dc.tails[0].end());
      dc.tails[0] = std::move(t0);
    }
    // W:137-138
    if (k != P.size()) No(side + "vertex count mismatch");
    info[o_fa].palette = {uint16_t(o_hd), uint16_t(o_ua)};
    summary += (summary.empty() ? "" : "; ") + side + "layout " + Name(lay[si]) + ", " + std::to_string(P.size()) +
               " vertices, rings " + std::to_string(ne) + "/" + std::to_string(nb) + ", palette [" + std::to_string(o_hd) +
               ", " + std::to_string(o_ua) + "]";
  }
  // W:145-148
  x.res[u[1]].blob = tpr::BuildMdlGeo(geo);
  x.res[u[2]].blob = tpr::BuildMdlInfo(info);
  x.data = std::move(data);
  Bytes out = x.Build(1);
  tb = std::move(out);
  cb = std::move(cat);
  if (log) *log = summary;
}

}  // namespace

std::optional<T1Layout> DetectT1Layout(std::span<const uint8_t> cat, std::string* why) {
  try {
    const auto co = CodeObj(cat);
    const T1Layout l = SideLayout(co, kSides[0]), r = SideLayout(co, kSides[1]);
    if (l != r) No(std::string("sides differ (left ") + Name(l) + ", right " + Name(r) + ")");
    return l;
  } catch (const Refuse& e) {
    if (why) *why = e.why;
  } catch (const ConvertError& e) {
    if (why) *why = std::string("malformed: ") + e.what();
  }
  return std::nullopt;
}

bool TwistWrists(std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat, T1Layout expect, std::string* why) {
  Bytes t = tpr, c = cat;
  try {
    Patch(t, c, expect, why);
  } catch (const Refuse& e) {
    if (why) *why = e.why;
    return false;
  } catch (const ConvertError& e) {
    if (why) *why = std::string("malformed: ") + e.what();
    return false;
  }
  tpr = std::move(t);
  cat = std::move(c);
  return true;
}

void TwistPass(const SuitFix& fix, std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat) {
  std::string why;
  if (!TwistWrists(tpr, cat, fix.t1, &why)) core::Fail("wrist twist: " + why);
}

}  // namespace doa4::suitconv::wrist
