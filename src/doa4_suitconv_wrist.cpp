// Suit converter (X040): the wrist fixes. See doa4_suitconv_wrist.h.
// T1: a port of patch() in oracle_040/scripts_snapshot/fixes_w/wrist_twist_w.py (W below); W:n = that file's line n.

#include "doa4_suitconv_fp.h"

#include "doa4_suitconv_wrist.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <map>
#include <set>
#include <utility>

#include "doa4_suitconv_be.h"
#include "doa4_suitconv_core.h"
#include "doa4_suitconv_hands.h"
#include "doa4_suitconv_num.h"
#include "doa4_suitconv_tpr.h"

namespace doa4::suitconv::wrist {

// ---- W2 (X040 Task 4): sleeve_wrists, snapshot physics_spike/scripts/wrist_backing.py (WB:n = its line n).
namespace {

using core::Vec3;

// every 3-vector `@` of wrist_backing.py: numpy's dot (OpenBLAS ddot, fused; CENSUS.md row 2: port exactly)
double Dot3(const Vec3& x, const Vec3& y) { return num::NpDotFused(x.data(), y.data(), 3); }
Vec3 Sub3(const Vec3& a, const Vec3& b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
Vec3 Add3(const Vec3& a, const Vec3& b) { return {a[0] + b[0], a[1] + b[1], a[2] + b[2]}; }
Vec3 Mul3(const Vec3& a, double k) { return {a[0] * k, a[1] * k, a[2] * k}; }
// float(np.linalg.norm(v)) without axis: sqrt of the fused dot v . v (CENSUS.md row 1)
double Norm3(const Vec3& v) { return std::sqrt(Dot3(v, v)); }

std::string CodeHex(int64_t c) {  // Python's hex(): lower case, no padding
  char b[24];
  std::snprintf(b, sizeof b, "0x%llx", static_cast<unsigned long long>(c));
  return b;
}
[[noreturn]] void W2Fail(const std::string& s) { core::Fail("wrist sleeve: " + s); }

struct NewVert {
  Vec3 pos{};
  core::Weights w;
  size_t src = 0;  // the ring vertex whose raws (list(v[2])) and srcv entry it copies
};

}  // namespace

Vec3 ClosestPoint(const Vec3& q, const Vec3& a, const Vec3& b, const Vec3& c) {  // WB:39-61
  const Vec3 ab = Sub3(b, a), ac = Sub3(c, a), ap = Sub3(q, a);
  const double d1 = Dot3(ab, ap), d2 = Dot3(ac, ap);
  if (d1 <= 0 && d2 <= 0) return a;
  const Vec3 bp = Sub3(q, b);
  const double d3 = Dot3(ab, bp), d4 = Dot3(ac, bp);
  const Vec3 cp = Sub3(q, c);
  const double d5 = Dot3(ab, cp), d6 = Dot3(ac, cp);
  const double vc = d1 * d4 - d3 * d2;
  const double vb = d5 * d2 - d1 * d6;
  const double va = d3 * d6 - d5 * d4;
  if (d3 >= 0 && d4 <= d3) return b;
  if (d6 >= 0 && d5 <= d6) return c;
  if (vc <= 0 && d1 >= 0 && d3 <= 0) return Add3(a, Mul3(ab, d1 / (d1 - d3)));
  if (vb <= 0 && d2 >= 0 && d6 <= 0) return Add3(a, Mul3(ac, d2 / (d2 - d6)));
  if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0)
    return Add3(b, Mul3(Sub3(c, b), (d4 - d3) / ((d4 - d3) + (d5 - d6))));
  const double den = va + vb + vc;
  return Add3(Add3(a, Mul3(ab, vb / den)), Mul3(ac, vc / den));  // a + ab * (vb / den) + ac * (vc / den)
}

void SleeveWrists(std::vector<std::optional<core::Object>>& objects, const core::PyDict<int64_t, int64_t>& chan2id,
                  const core::PyDict<int64_t, Vec3>& bind4, const int (&sleeve)[4], std::string* dump) {
  // W2 body starts
  // convert.py:1775-1777: back = BACK / 1000, front = FRONT / 1000, depth = DEPTH / 1000 (floats), hand_end = 4th > 0
  const double back = sleeve[0] / 1000.0, front = sleeve[1] / 1000.0, depth = sleeve[2] / 1000.0;
  const bool hand_end = sleeve[3] > 0;
  constexpr int64_t kSides[2][2] = {{0x9105, 0x9005}, {0x910B, 0x900B}};  // WB:22 SIDES (band owner, hand)
  std::string text;
  for (const auto& side : kSides) {
    const int64_t band_code = side[0], hand_code = side[1];
    const std::string bc = CodeHex(band_code);
    const int64_t* pb = chan2id.Find(band_code);
    if (!pb) W2Fail("no channel " + bc);
    const int64_t* ph = chan2id.Find(hand_code);
    if (!ph) W2Fail("no channel " + CodeHex(hand_code));
    const int64_t bid = *pb, hid = *ph;
    // WB:140-145
    if (bid < 0 || bid >= static_cast<int64_t>(objects.size()) || !objects[static_cast<size_t>(bid)] ||
        objects[static_cast<size_t>(bid)]->pal.empty())
      W2Fail("band " + bc + " missing or rigid");
    std::vector<core::Part*> bparts;
    for (core::Part* q : objects[static_cast<size_t>(bid)]->ps)
      if (!q->native) bparts.push_back(q);
    if (bparts.size() != 1) W2Fail("band " + bc + ": expected one converted decl, got " + std::to_string(bparts.size()));
    core::Part& p = *bparts[0];
    if (p.h4 || p.bust) W2Fail("band " + bc + ": part with per-vertex extras");
    const size_t n_side0 = p.verts.size();
    const size_t nv = p.verts.size();
    std::vector<Vec3> P(nv);
    std::vector<double> hw(nv);
    for (size_t i = 0; i < nv; ++i) {
      P[i] = p.verts[i].pos;
      hw[i] = p.verts[i].w4.Get(hid, 0.0);
    }
    // _tris(p, strip_tris), WB:25-31
    if (p.ib.size() != static_cast<size_t>(p.icount) * 2) W2Fail("band " + bc + ": index buffer is not icount u16s");
    std::vector<uint16_t> idx0(p.icount);
    for (size_t i = 0; i < idx0.size(); ++i) idx0[i] = static_cast<uint16_t>((p.ib[2 * i] << 8) | p.ib[2 * i + 1]);
    std::vector<std::array<uint16_t, 3>> tris;
    for (const core::Bytes& m : p.meshes) {
      const uint32_t st = core::U32(m, 0x10), cnt = core::U32(m, 0x14);
      const size_t a = std::min<size_t>(st, idx0.size());
      const size_t b = std::min<size_t>(static_cast<uint64_t>(st) + cnt, idx0.size());
      for (const auto& t : core::StripTris(std::span<const uint16_t>(idx0.data() + a, b - a))) {
        for (uint16_t i : t)
          if (i >= nv) W2Fail("band " + bc + ": triangle index past the vertices");
        tris.push_back(t);
      }
    }
    // T and nrm (WB:153-159): np.cross, then nrm /= np.maximum(np.linalg.norm(nrm, axis=1), 1e-20)
    std::vector<std::array<Vec3, 3>> T(tris.size());
    std::vector<Vec3> nrm(tris.size());
    for (size_t i = 0; i < tris.size(); ++i) {
      T[i] = {P[tris[i][0]], P[tris[i][1]], P[tris[i][2]]};
      const Vec3 u = Sub3(T[i][1], T[i][0]), v = Sub3(T[i][2], T[i][0]);
      Vec3 c{u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
      const double sq[3] = {c[0] * c[0], c[1] * c[1], c[2] * c[2]};
      const double n = std::sqrt(num::NpSumLastAxis(std::span<const double>(sq, 3)));
      const double m = std::isnan(n) ? n : (n > 1e-20 ? n : 1e-20);  // np.maximum propagates a NaN
      for (int k = 0; k < 3; ++k) c[k] = c[k] / m;
      nrm[i] = c;
    }
    // weld ids by first sight (WB:160-162), edges (WB:163-168)
    std::map<std::array<int32_t, 3>, int64_t> key;
    std::vector<int64_t> weld(nv);
    for (size_t i = 0; i < nv; ++i) {
      const std::array<int32_t, 3> k{hands::WeldCoord(P[i][0]), hands::WeldCoord(P[i][1]), hands::WeldCoord(P[i][2])};
      const int64_t next = static_cast<int64_t>(key.size());
      weld[i] = key.emplace(k, next).first->second;
    }
    std::map<std::pair<int64_t, int64_t>, int64_t> edges;
    for (const auto& t : tris) {
      const int64_t a = weld[t[0]], b = weld[t[1]], c = weld[t[2]];
      if (a != b && b != c && a != c)
        for (const auto& [x, y] : {std::pair{a, b}, std::pair{b, c}, std::pair{c, a}}) ++edges[{std::min(x, y), std::max(x, y)}];
    }
    using Edge = std::pair<uint16_t, uint16_t>;
    const auto open_edges = [&](auto sel) {  // WB:169-176
      std::vector<Edge> out;
      for (const auto& t : tris)
        for (const auto& [x, y] : {Edge{t[0], t[1]}, Edge{t[1], t[2]}, Edge{t[2], t[0]}}) {
          const int64_t wx = weld[x], wy = weld[y];
          if (wx == wy) continue;
          const auto it = edges.find({std::min(wx, wy), std::max(wx, wy)});
          if (it != edges.end() && it->second == 1 && sel(hw[x]) && sel(hw[y])) out.push_back({x, y});
        }
      return out;
    };
    const std::vector<Edge> cold = open_edges([](double h) { return h < 1e-6; });
    if (cold.size() < 8) W2Fail("band " + bc + ": too few forearm-only open edges (" + std::to_string(cold.size()) + ")");
    std::set<int64_t> fids;  // WB:166
    for (const auto& [x, y] : cold)
      for (uint16_t j : {x, y})
        for (const auto& [k, w] : p.verts[j].w4.items())
          if (w > 0.999) fids.insert(k);
    if (fids.size() != 1) W2Fail("band " + bc + ": expected one forearm bone, got " + std::to_string(fids.size()));
    const int64_t fid = *fids.begin();
    const Vec3* pj = bind4.Find(hid);
    if (!pj) W2Fail("no bind position for object " + std::to_string(hid));
    const Vec3* pf = bind4.Find(fid);
    if (!pf) W2Fail("no bind position for object " + std::to_string(fid));
    const Vec3 J = *pj;
    Vec3 ax = Sub3(J, *pf);
    const double axl = Norm3(ax);
    for (int k = 0; k < 3; ++k) ax[k] = ax[k] / axl;
    for (const auto& [x, y] : cold)
      for (uint16_t j : {x, y})
        if (!(Dot3(Sub3(p.verts[j].pos, J), ax) < 0)) W2Fail("band " + bc + ": ring not on the forearm side");
    struct End {
      const char* name;
      std::vector<Edge> seam;
      double sgn;
    };
    std::vector<End> ends_todo{{"forearm", cold, 1.0}};
    if (hand_end) {
      const std::vector<Edge> hot = open_edges([](double h) { return h > 0.999; });
      if (hot.size() < 8) W2Fail("band " + bc + ": too few hand-only open edges (" + std::to_string(hot.size()) + ")");
      for (const auto& [x, y] : hot)
        for (uint16_t j : {x, y})
          if (!(Dot3(Sub3(p.verts[j].pos, J), ax) > -0.002)) W2Fail("band " + bc + ": hand ring not at the hand");
      ends_todo.push_back({"hand", hot, -1.0});
    }
    // front rings every 3 mm at most (WB:180-181)
    const int nf = std::max(1, static_cast<int>(std::ceil(front / 0.003 - 1e-9)));
    std::vector<double> fronts(static_cast<size_t>(nf));
    for (int i = 0; i < nf; ++i) fronts[static_cast<size_t>(i)] = (front * (i + 1)) / nf;
    const auto rad = [&](const Vec3& q) {  // WB:183-185
      const Vec3 qj = Sub3(q, J);
      const double s = Dot3(qj, ax);
      const Vec3 r = Sub3(qj, Mul3(ax, s));  // (q - J) - ((q - J) @ ax) * ax
      const double n = Norm3(r);
      return Vec3{r[0] / n, r[1] / n, r[2] / n};
    };
    for (const End& end : ends_todo) {
      // WB:187-193: the mesh that ends at the index buffer's end holds every seam vertex
      std::vector<uint16_t> idx(p.icount);
      for (size_t i = 0; i < idx.size(); ++i) idx[i] = static_cast<uint16_t>((p.ib[2 * i] << 8) | p.ib[2 * i + 1]);
      int n_ends = 0;
      size_t end_k = 0;
      for (size_t k = 0; k < p.meshes.size(); ++k)
        if (static_cast<uint64_t>(core::U32(p.meshes[k], 0x10)) + core::U32(p.meshes[k], 0x14) == p.icount) {
          if (n_ends == 0) end_k = k;
          ++n_ends;
        }
      if (n_ends != 1) W2Fail("band " + bc + ": no mesh ends at the index buffer end");
      const core::Bytes end_mesh = p.meshes[end_k];
      const uint32_t st = core::U32(end_mesh, 0x10), cnt = core::U32(end_mesh, 0x14);
      std::set<uint16_t> in_mesh;
      for (size_t i = st; i < static_cast<size_t>(st) + cnt && i < idx.size(); ++i)
        if (idx[i] != 0xFFFF) in_mesh.insert(idx[i]);
      for (const auto& [x, y] : end.seam)
        if (!in_mesh.count(x) || !in_mesh.count(y)) W2Fail("band " + bc + ": seam triangles outside the last mesh");
      const size_t n0 = p.verts.size();
      std::map<uint16_t, std::vector<size_t>> ring;  // only membership and lookup are used: order-free
      std::vector<NewVert> nvs;
      for (const auto& [x, y] : end.seam)
        for (uint16_t j : {x, y}) {
          if (ring.count(j)) continue;
          const core::Vert& v = p.verts[j];
          const Vec3 q = v.pos;
          const Vec3 sa = Mul3(ax, end.sgn);  // sgn * ax
          // back (under the rigid neighbour), then the seam ring: q - sgn * ax * back - rad(q) * depth, q - rad(q) * depth
          std::vector<NewVert> cps;
          cps.push_back({Sub3(Sub3(q, Mul3(sa, back)), Mul3(rad(q), depth)), v.w4, j});
          cps.push_back({Sub3(q, Mul3(rad(q), depth)), v.w4, j});
          for (double fr : fronts) {
            // _closest(q + sgn * ax * fr, T): first minimum (strict <) from +inf
            const Vec3 target = Add3(q, Mul3(sa, fr));
            double best = std::numeric_limits<double>::infinity();
            size_t ti = SIZE_MAX;
            Vec3 c{};
            for (size_t i = 0; i < T.size(); ++i) {
              const Vec3 r = ClosestPoint(target, T[i][0], T[i][1], T[i][2]);
              const double d = Norm3(Sub3(target, r));
              if (d < best) {
                best = d;
                ti = i;
                c = r;
              }
            }
            if (ti == SIZE_MAX) W2Fail("band " + bc + ": no triangle for the front ring");
            const auto& [a, b, cc] = tris[ti];
            const Vec3 A = T[ti][0], B = T[ti][1], C = T[ti][2];
            // lstsq([B - A, C - A].T, c - A): the closed form of CENSUS.md Step 3, operands in its order, no FMA
            const Vec3 e1 = Sub3(B, A), e2 = Sub3(C, A), rr = Sub3(c, A);
            const double d00 = e1[0] * e1[0] + e1[1] * e1[1] + e1[2] * e1[2];
            const double d01 = e1[0] * e2[0] + e1[1] * e2[1] + e1[2] * e2[2];
            const double d11 = e2[0] * e2[0] + e2[1] * e2[1] + e2[2] * e2[2];
            const double b0 = e1[0] * rr[0] + e1[1] * rr[1] + e1[2] * rr[2];
            const double b1 = e2[0] * rr[0] + e2[1] * rr[1] + e2[2] * rr[2];
            const double den = d00 * d11 - d01 * d01;
            if (den == 0.0) W2Fail("band " + bc + ": degenerate triangle at the front ring");
            const double l1 = (d11 * b0 - d01 * b1) / den;
            const double l2 = (d00 * b1 - d01 * b0) / den;
            if (!std::isfinite(l1) || !std::isfinite(l2)) W2Fail("band " + bc + ": degenerate triangle at the front ring");
            // w[bone] = w.get(bone, 0.0) + li * ww over (1 - l1 - l2, a), (l1, b), (l2, cc), each vertex's dict order
            std::vector<std::pair<int64_t, double>> w;
            const std::pair<double, uint16_t> corners[3] = {{(1.0 - l1) - l2, a}, {l1, b}, {l2, cc}};
            for (const auto& [li, vi] : corners)
              for (const auto& [bone, ww] : p.verts[vi].w4.items()) {
                auto it = std::find_if(w.begin(), w.end(), [&](const auto& e) { return e.first == bone; });
                if (it == w.end()) {
                  w.push_back({bone, 0.0 + li * ww});
                } else {
                  it->second = it->second + li * ww;
                }
              }
            std::vector<std::pair<int64_t, double>> kept;
            for (const auto& [bone, ww] : w)
              if (ww > 1e-6) kept.push_back({bone, ww});
            // tot = sum(w.values()): the values are numpy float64, which CPython's sum adds one by one from the int 0
            // (its compensated path is for exact floats only; np_runs/x040/task4/sum_probe.py)
            double tot = 0.0;
            for (const auto& [bone, ww] : kept) tot = tot + ww;
            core::Weights wn;
            for (const auto& [bone, ww] : kept) wn.Put(bone, ww / tot);
            cps.push_back({Sub3(c, Mul3(nrm[ti], depth)), wn, j});
          }
          for (NewVert& cp : cps) {
            ring[j].push_back(n0 + nvs.size());
            nvs.push_back(std::move(cp));
          }
        }
      if (!(n0 + nvs.size() < 0xFFFF)) W2Fail("band " + bc + ": 65535 or more vertices");
      std::vector<uint16_t> add;
      for (const auto& [x, y] : end.seam)
        for (size_t r = 0; r < fronts.size() + 1; ++r) {
          const uint16_t xa = static_cast<uint16_t>(ring[x][r]), ya = static_cast<uint16_t>(ring[y][r]),
                         xb = static_cast<uint16_t>(ring[x][r + 1]), yb = static_cast<uint16_t>(ring[y][r + 1]);
          for (const auto& t : {std::array<uint16_t, 3>{xa, ya, xb}, std::array<uint16_t, 3>{ya, yb, xb},
                                std::array<uint16_t, 3>{xa, xb, ya}, std::array<uint16_t, 3>{ya, xb, yb}})
            for (uint16_t i : {uint16_t(0xFFFF), t[0], t[1], t[2]}) add.push_back(i);
        }
      std::vector<uint16_t> idx2 = idx;
      idx2.insert(idx2.end(), add.begin(), add.end());
      const size_t lo = std::min<size_t>(st, idx2.size());
      const size_t got = core::StripTris(std::span<const uint16_t>(idx2.data() + lo,
                                                                    std::min<size_t>(static_cast<size_t>(st) + cnt + add.size(), idx2.size()) - lo))
                             .size();
      const size_t was = core::StripTris(std::span<const uint16_t>(idx.data() + std::min<size_t>(st, idx.size()),
                                                                    std::min<size_t>(static_cast<size_t>(st) + cnt, idx.size()) -
                                                                        std::min<size_t>(st, idx.size())))
                             .size();
      if (got != was + 4 * (fronts.size() + 1) * end.seam.size()) W2Fail("band " + bc + ": sleeve triangles lost in the strip");
      // commit (WB:236-244)
      const bool ext_srcv = p.has_srcv && p.srcv.size() == n0;
      for (const NewVert& nv2 : nvs) {
        core::Vert v;
        v.pos = nv2.pos;
        v.w4 = nv2.w;
        p.verts.push_back(v);
        const auto raw = p.Raw(nv2.src);
        const std::vector<uint8_t> copy(raw.begin(), raw.end());
        p.raws.insert(p.raws.end(), copy.begin(), copy.end());
        if (ext_srcv) p.srcv.push_back(p.srcv[nv2.src]);
      }
      p.ib.clear();
      for (uint16_t i : idx2) {
        p.ib.push_back(static_cast<uint8_t>(i >> 8));
        p.ib.push_back(static_cast<uint8_t>(i & 0xFF));
      }
      p.icount = static_cast<uint32_t>(idx2.size());
      size_t k = 0;  // p.meshes.index(ends[0]): the first equal record
      while (k < p.meshes.size() && p.meshes[k] != end_mesh) ++k;
      p.meshes[k] = tpr::MeshPatch(end_mesh, std::nullopt, std::nullopt, std::nullopt, uint64_t(cnt) + add.size());
      (void)end.name;
    }
    if (dump) {
      char head[96];
      std::snprintf(head, sizeof head, "side %#06llx n0 %zu new %zu\n", static_cast<unsigned long long>(band_code), n_side0,
                    p.verts.size() - n_side0);
      text += head;
      for (size_t i = n_side0; i < p.verts.size(); ++i) {
        text += "v " + std::to_string(i);
        for (const auto& [b, w] : p.verts[i].w4.items()) {
          char h[40];
          std::snprintf(h, sizeof h, " %lld:%08x", static_cast<long long>(b),
                        static_cast<unsigned>(std::bit_cast<uint32_t>(num::PackF32(w))));
          text += h;
        }
        text += "\n";
      }
    }
  }
  if (dump) *dump = std::move(text);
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
