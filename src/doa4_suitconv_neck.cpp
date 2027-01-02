// Suit converter (X040 Task 6): the neck cover, rules N3 and N4. See doa4_suitconv_neck.h. Line numbers are the frozen
// snapshot's (doax2_work/oracle_040/scripts_snapshot/physics_spike/scripts): convert.py and neck_cover.py.

#include "doa4_suitconv_fp.h"

#include "doa4_suitconv_neck.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <string>

#include "doa4_suitconv_be.h"
#include "doa4_suitconv_num.h"
#include "doa4_suitconv_sort.h"

namespace doa4::suitconv::neck {

namespace {

using core::Assert;
using core::Fail;
using core::Model;
using core::Part;
using core::Vec3;
using Key = std::array<int64_t, 3>;
using Tri = std::array<int64_t, 3>;

constexpr double kPi = 3.141592653589793;   // np.pi
constexpr double kDeg = 180.0 / kPi;        // npy_rad2deg: x * (180.0 / NPY_PI)

double Hypot(double x, double y) { return std::sqrt(x * x + y * y); }  // np.hypot (census row 5)

// int(round(c * 10000)) per coordinate
Key KeyOf(double x, double y, double z) { return Key{Key4(x), Key4(y), Key4(z)}; }

template <class T>
const T& At(const std::vector<T>& v, int64_t i) {
  if (i < 0 || static_cast<uint64_t>(i) >= v.size()) Fail("IndexError: list index out of range");
  return v[static_cast<size_t>(i)];
}

// struct.unpack(f'>{n}H', b): exactly 2n bytes.
std::vector<uint16_t> UnpackH(const tpr::Bytes& b, uint64_t n) {
  if (b.size() != 2 * n) Fail("struct.error: unpack requires a buffer of " + std::to_string(2 * n) + " bytes");
  return be::Reader(b).U16s(0, n);
}

// idx[st:st + cnt] (Python slicing: clamped)
std::vector<uint16_t> Slice(const std::vector<uint16_t>& idx, uint64_t st, uint64_t cnt) {
  const uint64_t a = std::min<uint64_t>(st, idx.size()), b = std::min<uint64_t>(st + cnt, idx.size());
  return b > a ? std::vector<uint16_t>(idx.begin() + a, idx.begin() + b) : std::vector<uint16_t>{};
}

// neck_cover._strip_tris (:21-31): every triangle of the strip, NOT swapped (unlike convert.strip_tris).
void StripTris(const std::vector<uint16_t>& idx, int64_t off, std::vector<Tri>& out) {
  std::vector<uint16_t> run;
  for (uint16_t i : idx) {
    if (i == 0xFFFF) {
      run.clear();
      continue;
    }
    run.push_back(i);
    if (run.size() >= 3) {
      const int64_t a = run[run.size() - 3], b = run[run.size() - 2], c = run[run.size() - 1];
      if (a != b && b != c && a != c) out.push_back(Tri{a + off, b + off, c + off});
    }
  }
}

// The decl's position element (stream 0, usage 0, usage index 0): [e for e in dc.elems if ...][0].
const tpr::DeclElem& PosElem(const tpr::Decl& dc) {
  for (const auto& e : dc.elems)
    if (e.a == 0 && e.e == 0 && e.f == 0) return e;
  Fail("IndexError: list index out of range");
}

// The positions of a decl, '>3f' widened to double.
std::vector<Vec3> DeclPositions(const Model& m, const tpr::Decl& dc) {
  const auto [base, sz] = tpr::BufSpan(At(m.vbs, dc.Vb()));
  (void)sz;
  const tpr::DeclElem& pe = PosElem(dc);
  const be::Reader r(m.x.data);
  std::vector<Vec3> P;
  for (uint32_t j = 0; j < dc.head[5]; ++j) {
    const int64_t o = int64_t(base) + int64_t(j) * dc.Stride() + pe.b;
    P.push_back(Vec3{r.F32(o), r.F32(o + 4), r.F32(o + 8)});
  }
  return P;
}

struct HeadPiece {
  int64_t o = 0;
  std::vector<Vec3> P;
  std::vector<Tri> T;
};

// head_piece(head) (:71-91)
HeadPiece HeadPieceOf(const Model& head) {
  std::vector<int64_t> pieces;
  for (size_t o = 0; o < head.info.size(); ++o)
    if (std::find(head.info[o].palette.begin(), head.info[o].palette.end(), 65535) != head.info[o].palette.end())
      pieces.push_back(static_cast<int64_t>(o));
  Assert(pieces.size() == 1, "('head part: expected exactly one neck piece', " + std::to_string(pieces.size()) + ")");
  HeadPiece hp;
  hp.o = pieces[0];
  const tpr::ObjGeo& g = At(head.geo, hp.o);
  Assert(g.decls.size() == 1, "('head neck piece: one decl expected', " + std::to_string(g.decls.size()) + ")");
  const tpr::Decl& dc = g.decls[0];
  hp.P = DeclPositions(head, dc);
  const auto [ib_base, ib_sz] = tpr::BufSpan(At(head.ibs, dc.head[2]));
  (void)ib_sz;
  const std::vector<uint16_t> idx = be::Reader(head.x.data).U16s(ib_base, dc.head[3]);
  for (const auto& m : g.meshes) {
    if (core::U32(m, 8) != 0) continue;
    StripTris(Slice(idx, core::U32(m, 0x10), core::U32(m, 0x14)), 0, hp.T);
  }
  Assert(!hp.T.empty(), "head neck piece has no triangles");
  return hp;
}

double Mean(const std::vector<double>& v) { return num::NpMean1D(v); }

// _ray_r(P, T, cx, cz, y, ang) (:94-111): the largest t of a hit, or nullopt.
std::optional<double> RayR(const std::vector<Vec3>& P, const std::vector<Tri>& T, double cx, double cz, double y,
                           double ang) {
  const Vec3 o{cx, y, cz};
  const Vec3 d{num::Sin(ang), 0.0, -num::Cos(ang)};
  bool any = false;
  double best = 0.0;
  for (const Tri& t : T) {
    const Vec3& v0 = At(P, t[0]);
    const Vec3& v1 = At(P, t[1]);
    const Vec3& v2 = At(P, t[2]);
    const Vec3 e1{v1[0] - v0[0], v1[1] - v0[1], v1[2] - v0[2]};
    const Vec3 e2{v2[0] - v0[0], v2[1] - v0[1], v2[2] - v0[2]};
    const Vec3 h{d[1] * e2[2] - d[2] * e2[1], d[2] * e2[0] - d[0] * e2[2], d[0] * e2[1] - d[1] * e2[0]};  // np.cross
    const double eh[3] = {e1[0] * h[0], e1[1] * h[1], e1[2] * h[2]};
    const double a = num::NpSumLastAxis(eh);
    const bool ok = std::fabs(a) > 1e-12;
    const double f = ok ? 1.0 / a : 0.0;
    const Vec3 s{o[0] - v0[0], o[1] - v0[1], o[2] - v0[2]};
    const double sh[3] = {s[0] * h[0], s[1] * h[1], s[2] * h[2]};
    const double u = f * num::NpSumLastAxis(sh);
    const Vec3 q{s[1] * e1[2] - s[2] * e1[1], s[2] * e1[0] - s[0] * e1[2], s[0] * e1[1] - s[1] * e1[0]};  // np.cross
    const double v = f * ((q[0] * d[0] + q[1] * d[1]) + q[2] * d[2]);  // q @ d, plain (census row 2)
    const double eq[3] = {e2[0] * q[0], e2[1] * q[1], e2[2] * q[2]};
    const double tt = f * num::NpSumLastAxis(eq);
    const bool hit = ok && (u >= -1e-6) && (v >= -1e-6) && (u + v <= 1 + 1e-6) && (tt > 0);
    if (hit && (!any || tt > best)) {
      best = tt;
      any = true;
    }
  }
  return any ? std::optional<double>(best) : std::nullopt;
}

// numpy's float64 remainder (npy_remainder / npy_divmod, numpy/core/src/npymath/npy_math_internal.h.src): fmod, then the
// divisor added when the result and the divisor differ in sign; a zero result takes the divisor's sign.
double NpRemainder(double a, double b) {
  double mod = std::fmod(a, b);
  if (b == 0.0) return mod;
  if (mod != 0.0) {
    if ((b < 0) != (mod < 0)) mod += b;
  } else {
    mod = std::copysign(0.0, b);
  }
  return mod;
}

// The triangles of the non-native parts with an index buffer, positions minus own (the (P, T) of _trim_copy :121-131
// and of top_snap :255-265); owner < 0 takes every owner. skip_model (when non-null) omits that model's parts (used by
// TopSnap so suit accessories attached to neck_oid, such as vay_sk_d's halter neck-tie ribbon, cannot outrank the body
// skin neck's top ring).
void Surface(const std::vector<Part*>& parts, const Vec3& own, int64_t owner, std::vector<Vec3>& P, std::vector<Tri>& T,
             const Model* skip_model = nullptr) {
  for (const Part* p : parts) {
    if (p->native || (skip_model && p->model == skip_model) || (owner >= 0 && p->owner != owner) || p->ib.empty()) continue;
    const int64_t off = static_cast<int64_t>(P.size());
    for (const auto& v : p->verts) P.push_back(Vec3{v.pos[0] - own[0], v.pos[1] - own[1], v.pos[2] - own[2]});
    const std::vector<uint16_t> idx = UnpackH(p->ib, p->icount);
    for (const auto& m : p->meshes) StripTris(Slice(idx, core::U32(m, 0x10), core::U32(m, 0x14)), off, T);
  }
}

// top_snap (:232-304)
void TopSnap(const std::vector<Part*>& parts, int64_t neck_oid, const Vec3& own, const HeadPiece& hp, double cx, double cz,
             double margin, const Model* suit) {
  // the piece's top ring: its open loop with the highest mean y (max: first wins), sorted by angle
  const Loops hl = OpenLoops(hp.P, hp.T);
  auto mean_y = [](const Loops& l, const std::vector<int64_t>& L) {
    std::vector<double> y;
    for (int64_t i : L) y.push_back(At(l.pos, i)[1]);
    return Mean(y);
  };
  if (hl.loops.empty()) Fail("ValueError: max() arg is an empty sequence");
  size_t best = 0;
  double best_m = mean_y(hl, hl.loops[0]);
  for (size_t i = 1; i < hl.loops.size(); ++i) {
    const double m = mean_y(hl, hl.loops[i]);
    if (m > best_m) best = i, best_m = m;
  }
  std::vector<Vec3> ring;
  for (int64_t i : hl.loops[best]) ring.push_back(At(hl.pos, i));
  std::vector<double> ra0;
  for (const Vec3& r : ring) ra0.push_back(num::Atan2(r[0] - cx, -(r[2] - cz)));
  const std::vector<int64_t> o = RingOrder(ra0);
  std::vector<double> ra, ry, rr;
  for (int64_t i : o) {
    ra.push_back(At(ra0, i));
    ry.push_back(At(ring, i)[1]);
    rr.push_back(Hypot(At(ring, i)[0] - cx, At(ring, i)[2] - cz));
  }

  // the converted body neck's own surface, local to the neck node (exclude suit accessories attached to neck_oid)
  std::vector<Vec3> P;
  std::vector<Tri> T;
  Surface(parts, own, neck_oid, P, T, suit);
  const Loops nl = OpenLoops(P, T);
  double y_lo = hp.P.at(0)[1], y_hi = hp.P.at(0)[1];
  for (const Vec3& v : hp.P) y_lo = std::min(y_lo, v[1]), y_hi = std::max(y_hi, v[1]);
  // cand = sorted(loops with y_lo < mean < y_hi + 0.01, key=mean): stable
  std::vector<std::pair<double, size_t>> cand;
  for (size_t i = 0; i < nl.loops.size(); ++i) {
    const double m = mean_y(nl, nl.loops[i]);
    if (y_lo < m && m < y_hi + 0.01) cand.emplace_back(m, i);
  }
  std::stable_sort(cand.begin(), cand.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
  Assert(!cand.empty() && cand.back().first > 0.01, "('rule N4: no top loop of the converted neck above the neck node')");
  std::vector<Vec3> top;
  for (int64_t i : nl.loops[cand.back().second]) top.push_back(At(nl.pos, i));
  std::map<Key, Vec3> new_of;
  for (const Vec3& q : top) {
    const double a = num::Atan2(q[0] - cx, -(q[2] - cz));
    double y_t = RingAt(ra, ry, a);
    const double r_t = RingAt(ra, rr, a);
    y_t += margin;  // + margin in height too
    if (q[1] >= y_t) continue;
    const double r_new = r_t + margin;
    const double dx = q[0] - cx, dz = q[2] - cz;
    const double s = r_new / std::max(Hypot(dx, dz), 1e-9);
    new_of[KeyOf(q[0], q[1], q[2])] = Vec3{cx + dx * s, y_t, cz + dz * s};
  }
  for (Part* p : parts) {
    if (p->native || (suit && p->model == suit)) continue;
    for (auto& v : p->verts) {
      const auto it = new_of.find(KeyOf(v.pos[0] - own[0], v.pos[1] - own[1], v.pos[2] - own[2]));
      if (it != new_of.end()) v.pos = Vec3{it->second[0] + own[0], it->second[1] + own[1], it->second[2] + own[2]};
    }
  }
}

// _trim_copy (:114-193)
void TrimCopy(const std::vector<Part*>& parts, const Vec3& own, const std::vector<Vec3>& HP, double cx, double cz,
              double copy_min, double rim_band, const Model* suit, double on_suit) {
  std::vector<Part*> copies;
  for (Part* p : parts)
    if (p->native && p->head_piece_copy) copies.push_back(p);
  if (copies.empty()) return;
  std::vector<Vec3> P;
  std::vector<Tri> T0;
  Surface(parts, own, -1, P, T0);
  std::vector<Tri> T;
  for (const Tri& t : T0) {  // near: |mean y| < 0.12 and hypot(mean x - cx, mean z - cz) < 0.15
    const Vec3 &a = At(P, t[0]), &b = At(P, t[1]), &c = At(P, t[2]);
    const double mx = ((a[0] + b[0]) + c[0]) / 3.0, my = ((a[1] + b[1]) + c[1]) / 3.0, mz = ((a[2] + b[2]) + c[2]) / 3.0;
    if (std::fabs(my) < 0.12 && Hypot(mx - cx, mz - cz) < 0.15) T.push_back(t);
  }
  std::map<Key, double> exposed;
  for (const Vec3& v : HP) {
    const Key k = KeyOf(v[0], v[1], v[2]);
    if (exposed.count(k)) continue;
    const double dx = v[0] - cx, dz = v[2] - cz;
    const std::optional<double> rc = RayR(P, T, cx, cz, v[1], num::Atan2(dx, -dz));
    exposed[k] = Hypot(dx, dz) - (rc ? *rc : 0.0);
  }
  std::vector<double> ang_h;
  for (const Vec3& v : HP) ang_h.push_back(num::Atan2(v[0] - cx, -(v[2] - cz)) * kDeg);
  std::map<Key, bool> above_rim;
  for (size_t i = 0; i < HP.size(); ++i) {
    bool any = false;
    double ymin = 0.0;
    for (size_t j = 0; j < HP.size(); ++j) {
      const double w = NpRemainder(ang_h[j] - ang_h[i] + 180, 360) - 180;
      if (w * w < 10 * 10) {
        if (!any || HP[j][1] < ymin) ymin = HP[j][1];
        any = true;
      }
    }
    if (!any) Fail("ValueError: zero-size array to reduction operation minimum which has no identity");
    above_rim[KeyOf(HP[i][0], HP[i][1], HP[i][2])] = HP[i][1] > ymin + rim_band;
  }
  std::vector<Vec3> SV;
  for (const Part* p : parts)
    if (suit && p->model == suit && !p->native)
      for (const auto& v : p->verts) SV.push_back(v.pos);
  for (Part* cp : copies) {
    const size_t nv = cp->verts.size();
    std::vector<bool> up(nv), on_s(nv, false), need(nv);
    for (size_t i = 0; i < nv; ++i) {
      const Vec3& pos = cp->verts[i].pos;
      const Key k = KeyOf(pos[0] - own[0], pos[1] - own[1], pos[2] - own[2]);
      const auto ar = above_rim.find(k);
      up[i] = ar != above_rim.end() && ar->second;
      if (!SV.empty()) {
        double dmin = 0.0;
        for (size_t j = 0; j < SV.size(); ++j) {
          const double dd[3] = {(SV[j][0] - pos[0]) * (SV[j][0] - pos[0]), (SV[j][1] - pos[1]) * (SV[j][1] - pos[1]),
                                (SV[j][2] - pos[2]) * (SV[j][2] - pos[2])};
          const double dn = std::sqrt(num::NpSumLastAxis(dd));
          if (j == 0 || dn < dmin) dmin = dn;
        }
        on_s[i] = dmin <= on_suit;
      }
      const auto ex = exposed.find(k);
      need[i] = (ex != exposed.end() ? ex->second : 0.0) > copy_min && up[i];
    }
    const std::vector<uint16_t> idx = UnpackH(cp->ib, cp->icount);
    std::vector<uint16_t> out;
    std::vector<tpr::Bytes> meshes;
    for (const auto& m : cp->meshes) {
      const uint64_t at = out.size();
      const std::vector<uint16_t> seq = Slice(idx, core::U32(m, 0x10), core::U32(m, 0x14));
      for (size_t i = 0; i < seq.size(); i += 4) {  // keep_head_footprint wrote (a, b, c, restart) groups
        if (i + 3 > seq.size()) Fail("ValueError: not enough values to unpack (expected 3)");
        const size_t a = seq[i], b = seq[i + 1], c = seq[i + 2];
        if (a >= nv || b >= nv || c >= nv) Fail("IndexError: list index out of range");
        if ((need[a] || need[b] || need[c]) && up[a] && up[b] && up[c]) {
          if (on_s[a] || on_s[b] || on_s[c]) continue;
          out.insert(out.end(), {uint16_t(a), uint16_t(b), uint16_t(c), uint16_t(0xFFFF)});
        }
      }
      meshes.push_back(tpr::MeshPatch(m, std::nullopt, std::nullopt, at, out.size() - at));
    }
    if (out.empty()) out = {0, 0, 0, 0xFFFF};  // one degenerate triangle keeps the layout simple
    tpr::Bytes ib;
    for (uint16_t i : out) ib.push_back(uint8_t(i >> 8)), ib.push_back(uint8_t(i));
    cp->ib = std::move(ib);
    cp->icount = static_cast<uint32_t>(out.size());
    cp->meshes = std::move(meshes);
  }
}

// np.interp(a, ra_p, np.tile(f, 3)) with ra_p = [ra - 2pi, ra, ra + 2pi]
double TiledInterp(std::span<const double> ra, std::span<const double> f, double a) {
  std::vector<double> xp, fp;
  for (int k = -1; k <= 1; ++k)
    for (double x : ra) xp.push_back(k < 0 ? x - 2 * kPi : (k > 0 ? x + 2 * kPi : x));
  for (int k = 0; k < 3; ++k) fp.insert(fp.end(), f.begin(), f.end());
  const double x[1] = {a};
  return num::NpInterp(x, xp, fp).at(0);
}

}  // namespace

// ---------------------------------------------------------------- seams
std::vector<int64_t> RingOrder(std::span<const double> ang) { return num::NpArgsort(ang); }
double RingAt(std::span<const double> ra, std::span<const double> ry, double a) { return TiledInterp(ra, ry, a); }
int64_t Key4(double c) { return static_cast<int64_t>(num::RoundHalfEven(c * 10000)); }
double RimKey(double ang) { return num::PyRoundDigits(ang, 3); }
double PosKey(double v) { return num::PyRoundDigits(v, 4); }

// _open_loops (:196-229): uid / edges / adj keep insertion order, the walk takes the first unseen neighbour.
Loops OpenLoops(std::span<const Vec3> P, std::span<const std::array<int64_t, 3>> T) {
  std::map<Key, int64_t> uid;
  std::vector<int64_t> W;
  for (const Vec3& p : P) {
    const Key k = KeyOf(p[0], p[1], p[2]);
    const auto it = uid.find(k);
    if (it != uid.end()) {
      W.push_back(it->second);
    } else {
      const int64_t id = static_cast<int64_t>(uid.size());
      uid.emplace(k, id);
      W.push_back(id);
    }
  }
  Loops out;
  out.pos.assign(uid.size(), Vec3{0.0, 0.0, 0.0});
  for (size_t i = 0; i < P.size(); ++i) out.pos[static_cast<size_t>(W[i])] = P[i];  // pos[W] = P: the last one wins
  std::map<std::pair<int64_t, int64_t>, size_t> edge_at;  // Counter, in first-seen order
  std::vector<std::pair<std::pair<int64_t, int64_t>, int>> edges;
  for (const auto& t0 : T) {
    const Tri t{At(W, t0[0]), At(W, t0[1]), At(W, t0[2])};
    const std::pair<int64_t, int64_t> es[3] = {{t[0], t[1]}, {t[1], t[2]}, {t[2], t[0]}};
    for (const auto& e : es) {
      if (e.first == e.second) continue;
      const std::pair<int64_t, int64_t> k{std::min(e.first, e.second), std::max(e.first, e.second)};
      const auto it = edge_at.find(k);
      if (it == edge_at.end()) {
        edge_at.emplace(k, edges.size());
        edges.push_back({k, 1});
      } else {
        ++edges[it->second].second;
      }
    }
  }
  std::map<int64_t, size_t> adj_at;  // defaultdict(list), in first-seen order
  std::vector<std::pair<int64_t, std::vector<int64_t>>> adj;
  auto add = [&](int64_t a, int64_t b) {
    auto it = adj_at.find(a);
    if (it == adj_at.end()) {
      it = adj_at.emplace(a, adj.size()).first;
      adj.push_back({a, {}});
    }
    adj[it->second].second.push_back(b);
  };
  for (const auto& [e, n] : edges)
    if (n == 1) add(e.first, e.second), add(e.second, e.first);
  std::set<int64_t> seen;
  for (const auto& [s, nb] : adj) {
    if (seen.count(s)) continue;
    std::vector<int64_t> lp{s};
    int64_t cur = s;
    std::optional<int64_t> prev;
    seen.insert(s);
    while (true) {
      const auto& nbs = adj[adj_at.at(cur)].second;
      std::optional<int64_t> nx;
      for (int64_t v : nbs)
        if ((!prev || v != *prev) && !seen.count(v)) {
          nx = v;
          break;
        }
      if (!nx) break;
      prev = cur;
      cur = *nx;
      seen.insert(cur);
      lp.push_back(cur);
    }
    out.loops.push_back(std::move(lp));
  }
  return out;
}

// ---------------------------------------------------------------- find_neck_copy (convert.py:484-512)
std::pair<int64_t, int64_t> FindNeckCopy(const Model& ref, const Model& head, int64_t main_max) {
  auto posset = [](const Model& m, const tpr::Decl& dc) {
    std::set<std::array<double, 3>> s;  // -0.0 and 0.0 are one key, as in a Python tuple
    for (const Vec3& p : DeclPositions(m, dc)) s.insert({PosKey(p[0]), PosKey(p[1]), PosKey(p[2])});
    return s;
  };
  std::vector<std::pair<int64_t, int64_t>> pieces;
  for (size_t o = 0; o < head.info.size(); ++o)
    if (std::find(head.info[o].palette.begin(), head.info[o].palette.end(), 65535) != head.info[o].palette.end())
      for (size_t k = 0; k < At(head.geo, int64_t(o)).decls.size(); ++k) pieces.emplace_back(int64_t(o), int64_t(k));
  Assert(pieces.size() == 1, "('head part: expected exactly one neck piece (palette with 65535)', " +
                                 std::to_string(pieces.size()) + ")");
  const auto [o, k] = pieces[0];
  const auto want = posset(head, At(head.geo, o).decls[size_t(k)]);
  struct Best {
    int64_t hit, bo, bk;
  };
  std::vector<Best> best;
  for (size_t bo = 0; bo < ref.geo.size(); ++bo) {
    if (int64_t(bo) > main_max) continue;
    for (size_t bk = 0; bk < ref.geo[bo].decls.size(); ++bk) {
      const auto got = posset(ref, ref.geo[bo].decls[bk]);
      int64_t hit = 0;
      for (const auto& p : want) hit += got.count(p);
      best.push_back(Best{hit, int64_t(bo), int64_t(bk)});
    }
  }
  std::stable_sort(best.begin(), best.end(), [](const Best& a, const Best& b) {
    return a.hit != b.hit ? a.hit > b.hit : (a.bo != b.bo ? a.bo < b.bo : a.bk < b.bk);
  });
  if (best.empty()) Fail("IndexError: list index out of range");
  const Best b0 = best[0];
  Assert(double(b0.hit) >= 0.9 * double(want.size()), "('reference has no copy of the head neck piece', " +
                                                          std::to_string(b0.hit) + ", " + std::to_string(want.size()) + ")");
  Assert(best.size() < 2 || best[1].hit < b0.hit, "('two reference decls match the head neck piece')");
  return {b0.bo, b0.bk};
}

// ---------------------------------------------------------------- keep_head_footprint (neck_cover.py:34-68)
void KeepHeadFootprint(Part& part, const Model& head, const Vec3& own) {
  const HeadPiece hp = HeadPieceOf(head);
  std::set<Key> want;
  for (const Vec3& v : hp.P) want.insert(KeyOf(v[0], v[1], v[2]));
  std::vector<bool> ok;
  for (const auto& v : part.verts)
    ok.push_back(want.count(KeyOf(v.pos[0] - own[0], v.pos[1] - own[1], v.pos[2] - own[2])) != 0);
  const std::vector<uint16_t> idx = UnpackH(part.ib, part.icount);
  std::vector<uint16_t> out;
  std::vector<tpr::Bytes> meshes;
  int64_t kept = 0;
  for (const auto& m : part.meshes) {
    std::vector<uint16_t> run;
    const uint64_t at = out.size();
    for (uint16_t i : Slice(idx, core::U32(m, 0x10), core::U32(m, 0x14))) {
      if (i == 0xFFFF) {
        run.clear();
        continue;
      }
      run.push_back(i);
      if (run.size() >= 3) {
        const uint16_t a = run[run.size() - 3], b = run[run.size() - 2], c = run[run.size() - 1];
        if (a == b || b == c || a == c) continue;
        const std::array<uint16_t, 3> tri = run.size() % 2 ? std::array<uint16_t, 3>{a, b, c}
                                                           : std::array<uint16_t, 3>{b, a, c};  // the GPU's winding
        if (ok.at(a) && ok.at(b) && ok.at(c)) {
          out.insert(out.end(), {tri[0], tri[1], tri[2], uint16_t(0xFFFF)});
          ++kept;
        }
      }
    }
    meshes.push_back(tpr::MeshPatch(m, std::nullopt, std::nullopt, at, out.size() - at));
  }
  Assert(kept > 0, "no reference triangle lies on the head piece");
  tpr::Bytes ib;
  for (uint16_t i : out) ib.push_back(uint8_t(i >> 8)), ib.push_back(uint8_t(i));
  part.ib = std::move(ib);
  part.icount = static_cast<uint32_t>(out.size());
  part.meshes = std::move(meshes);
  part.head_piece_copy = true;  // part.src += ' head-piece footprint'
}

// ---------------------------------------------------------------- cover (neck_cover.py:307-383)
void Cover(std::vector<std::optional<core::Object>>& objects, const core::PyDict<int64_t, Vec3>& bind4, int64_t neck_oid,
           const Model& head, const Model* suit, bool snap_top) {
  constexpr double margin = 0.001, suit_margin = 0.0025, fade = 0.008, hold = 0.004, copy_min = 0.002, nape = 0.0;
  const HeadPiece hp = HeadPieceOf(head);
  std::vector<double> xs, zs;
  for (const Vec3& v : hp.P) xs.push_back(v[0]), zs.push_back(v[2]);
  const double cx = Mean(xs), cz = Mean(zs);
  double y_lo = hp.P.at(0)[1], y_hi = hp.P.at(0)[1];
  for (const Vec3& v : hp.P) y_lo = std::min(y_lo, v[1]), y_hi = std::max(y_hi, v[1]);
  const Vec3 own = bind4.At(neck_oid);
  std::map<double, std::optional<std::pair<double, double>>> rim_cache;  // round(ang, 3) -> (y, r)
  auto rim = [&](double ang) {
    const double key = RimKey(ang);
    auto it = rim_cache.find(key);
    if (it == rim_cache.end()) {
      std::optional<std::pair<double, double>> out;
      for (double y : num::NpArange(y_lo, y_hi, 0.0005)) {
        const std::optional<double> r = RayR(hp.P, hp.T, cx, cz, y, ang);
        if (r) {
          out = std::pair<double, double>{y, *r};
          break;
        }
      }
      it = rim_cache.emplace(key, out).first;
    }
    return it->second;
  };
  std::vector<Part*> parts;  // [p for ob in objects if ob is not None for p in ob[0]]
  for (const auto& ob : objects)
    if (ob)
      for (Part* p : ob->ps) parts.push_back(p);
  if (snap_top) TopSnap(parts, neck_oid, own, hp, cx, cz, margin, suit);
  std::set<const Part*> seen;
  for (Part* p : parts) {
    if (p->native || seen.count(p)) continue;
    seen.insert(p);
    const double m_ = (suit && p->model == suit) ? suit_margin : margin;
    for (auto& vt : p->verts) {
      const Vec3 L{vt.pos[0] - own[0], vt.pos[1] - own[1], vt.pos[2] - own[2]};
      const double dx = L[0] - cx, dz = L[2] - cz;
      const double rv = Hypot(dx, dz);
      if (rv < 1e-6 || L[1] > y_hi) continue;
      const double ang = num::Atan2(dx, -dz);
      std::optional<double> rh = RayR(hp.P, hp.T, cx, cz, L[1], ang);
      double k = 1.0;
      if (!rh) {
        const auto rm = rim(ang);
        if (!rm || L[1] >= rm->first || L[1] < rm->first - hold - fade) continue;
        rh = rm->second;
        const double a = std::min(1.0, 1.0 - (rm->first - hold - L[1]) / fade);
        k = a * a * (3 - 2 * a);
      }
      const double a_deg = std::fabs(ang * kDeg);
      double t_n = (a_deg - (nape - 10.0)) / 20.0;  // min(max(t, 0.0), 1.0): Python keeps t unless the bound is greater
      if (0.0 > t_n) t_n = 0.0;
      if (1.0 < t_n) t_n = 1.0;
      k *= t_n * t_n * (3 - 2 * t_n);
      if (k <= 0.0) continue;
      const double push = (*rh + m_ - rv) * k;
      if (push <= 0) continue;
      const double s = (rv + push) / rv;
      vt.pos = Vec3{cx + dx * s + own[0], L[1] + own[1], cz + dz * s + own[2]};
    }
  }
  TrimCopy(parts, own, hp.P, cx, cz, copy_min, 0.01, suit, 0.0005);
}

}  // namespace doa4::suitconv::neck
