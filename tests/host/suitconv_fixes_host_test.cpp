// Host test for the 0.4.0 converter fixes (Level::kX040): the per-suit fix table (doa4_suitconv_recipe.h SuitFixes,
// FixFor) and, from Task 3 on, the oracle groups of the passes (src/doa4_suitconv_wrist/_neck/_chains/_hair.cpp).
// Linked into suitconv_convert_host_test.exe by run_suitconv_convert_test.bat; its groups run from that test's main
// through RunFixesGroups, which adds its check and failure counts to the convert test's summary line.
//
// Groups: fix_table_shape (34 rows in Suits() order, each row equal to the one written out below by design, and the
// per-flag counts), fix_for_lookup (lookup by design string, a copied SuitRecipe finds its row, an unknown design gets
// the all-off row, and the rows where grouping by girl and by design prefix disagree); X040 Task 3, the T1 wrist twist
// on synthetic suits (wrist::DetectT1Layout / TwistWrists): t1_layout_detect (A, B, neither, both, mixed, no type-2
// map), t1_weight_formula (byte pins from the frozen Python patch() on the same input, both layouts), t1_refusals (one
// row per refusal, each with its own reason text, files unchanged). Its real-data groups (oracle040_t1,
// trace_x040_prefix_m1, t1_refusal_convert) are in suitconv_convert_host_test.cpp, beside the oracle environment.

#include "../../src/doa4_gamefiles.h"
#include "../../src/doa4_suitconv_recipe.h"
#include "../../src/doa4_suitconv_tpr.h"
#include "../../src/doa4_suitconv_wrist.h"
#include "suitconv_synth.h"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using namespace doa4::suitconv;

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* file, int line, const char* expr, const char* fmt = nullptr, ...) {
  ++g_checks;
  if (ok) return;
  ++g_failures;
  std::printf("FAIL %s:%d: %s", file, line, expr);
  if (fmt) {
    std::printf("  [");
    va_list ap;
    va_start(ap, fmt);
    std::vprintf(fmt, ap);
    va_end(ap);
    std::printf("]");
  }
  std::printf("\n");
}
#define CK(cond) Check((cond), __FILE__, __LINE__, #cond)
#define CKF(cond, ...) Check((cond), __FILE__, __LINE__, #cond, __VA_ARGS__)

void Group(const char* name) { std::printf("-- %s\n", name); }

bool SameStr(const char* a, const char* b) {
  if (!a || !b) return a == b;
  return std::strcmp(a, b) == 0;
}

bool SameFix(const SuitFix& a, const SuitFix& b) {
  return SameStr(a.design, b.design) && a.t1 == b.t1 && a.wrist_w == b.wrist_w &&
         a.holder_palette_ref == b.holder_palette_ref && a.neck == b.neck && SameStr(a.port_chains, b.port_chains) &&
         a.chain_head_on_neck == b.chain_head_on_neck && a.head_fit == b.head_fit && a.chain_rest_pull == b.chain_rest_pull &&
         a.hair_shapes == b.hair_shapes;
}

constexpr T1Layout A = T1Layout::kA, B = T1Layout::kB;
constexpr NeckHead nN = NeckHead::kNone, nK = NeckHead::kKasAA, nA = NeckHead::kAyaAA;
constexpr HeadFit hN = HeadFit::kNone, hV = HeadFit::kVks, hC = HeadFit::kVcr;

// Written out by hand from doax2_work/oracle_040/flags.tsv (the flags that made the oracle) and, for the layout,
// ledger X040-E4 (the 10 suits where the layout-A-only T1 script raised KeyError 0x9004). vls_cs_h's "36" is
// provisional (X040-R16). Columns: design, t1, wrist_w, holder_palette_ref, neck, port_chains, chain_head_on_neck,
// head_fit, chain_rest_pull, hair_shapes.
const SuitFix kWant[] = {
    {"vks_ch_d", A, false, false, nK, nullptr, false, hN, false, false},
    {"vks_cs_a", A, false, false, nK, "", true, hV, false, false},
    {"vks_on_o", A, false, false, nK, nullptr, false, hN, false, false},
    {"vks_hn_i", A, false, false, nK, "", false, hN, false, false},
    {"vay_cs_b", B, false, false, nA, "36", false, hN, false, false},
    {"vay_on_k", B, false, false, nA, nullptr, false, hN, false, false},
    {"vay_sk_d", B, false, false, nA, nullptr, false, hN, false, false},
    {"vht_cs_f", A, true, false, nN, nullptr, false, hN, false, false},
    {"vht_sp_h", A, true, false, nN, nullptr, false, hN, false, false},
    {"vht_on_e", A, true, false, nN, nullptr, false, hN, false, false},
    {"vks_wi_b", A, true, false, nN, nullptr, false, hN, false, false},
    {"vco_cs_i", A, true, true, nN, "36", false, hN, true, false},
    {"vco_sk_c", A, true, true, nN, nullptr, false, hN, false, false},
    {"vhe_on_c", A, true, true, nN, nullptr, false, hN, false, false},
    {"vco_ch_f", A, true, true, nN, nullptr, false, hN, false, false},
    {"vhe_cm_a", A, false, false, nN, nullptr, false, hN, false, false},
    {"vhe_on_d", A, false, false, nN, nullptr, false, hN, false, false},
    {"vhe_sk_a", A, false, false, nN, nullptr, false, hN, false, false},
    {"vhe_dl_l", A, false, false, nN, nullptr, false, hN, false, false},
    {"vls_cs_h", B, false, false, nN, "36", false, hN, false, false},
    {"vls_on_j", B, false, false, nN, nullptr, false, hN, false, false},
    {"vls_sp_a", B, false, false, nN, nullptr, false, hN, false, false},
    {"vcr_cs_g", A, false, false, nN, "36", false, hC, false, false},
    {"vcr_on_n", A, false, false, nN, nullptr, false, hN, false, false},
    {"vcr_ch_e", A, false, false, nN, nullptr, false, hN, false, false},
    {"vcr_cm_c", A, false, false, nN, nullptr, false, hN, false, false},
    {"vle_cs_c", B, false, false, nN, nullptr, false, hN, false, true},
    {"vle_on_i", B, false, false, nN, nullptr, false, hN, false, true},
    {"vle_sk_h", B, false, false, nN, nullptr, false, hN, false, true},
    {"vle_dl_a", B, false, false, nN, nullptr, false, hN, false, true},
    {"vtn_cs_e", A, false, false, nN, "0,1,38", false, hN, false, false},
    {"vtn_ch_i", A, false, false, nN, nullptr, false, hN, false, false},
    {"vtn_sh_c", A, false, false, nN, nullptr, false, hN, false, false},
    {"vls_on_b", A, false, false, nN, nullptr, false, hN, false, false},
};
static_assert(std::size(kWant) == 34);

void TestFixTableShape() {
  Group("fix_table_shape");
  const auto fixes = SuitFixes();
  const auto suits = Suits();
  CKF(fixes.size() == 34, "%zu rows", fixes.size());
  int b = 0, wrist = 0, holder = 0, neck = 0, chains = 0, head = 0, hair = 0, on_neck = 0, rest = 0;
  for (size_t i = 0; i < fixes.size() && i < suits.size(); ++i) {
    CKF(SameStr(fixes[i].design, suits[i].design), "row %zu is %s, Suits() has %s", i, fixes[i].design, suits[i].design);
    CKF(SameFix(fixes[i], kWant[i]), "row %zu (%s) differs from the written-out row", i, kWant[i].design);
    b += fixes[i].t1 == T1Layout::kB;
    wrist += fixes[i].wrist_w;
    holder += fixes[i].holder_palette_ref;
    neck += fixes[i].neck != NeckHead::kNone;
    chains += fixes[i].port_chains != nullptr;
    head += fixes[i].head_fit != HeadFit::kNone;
    hair += fixes[i].hair_shapes;
    on_neck += fixes[i].chain_head_on_neck;
    rest += fixes[i].chain_rest_pull;
  }
  std::printf("fix_table_shape: %zu rows; layout B %d, wrist %d, holder %d, neck %d, chains %d, head_fit %d, hair %d, "
              "chain_head_on_neck %d, chain_rest_pull %d\n",
              fixes.size(), b, wrist, holder, neck, chains, head, hair, on_neck, rest);
  CK(b == 10 && wrist == 8 && holder == 4 && neck == 7 && chains == 7 && head == 2 && hair == 4 && on_neck == 1 && rest == 1);
}

void TestFixForLookup() {
  Group("fix_for_lookup");
  const auto suits = Suits();
  for (size_t i = 0; i < suits.size(); ++i) {
    const SuitRecipe copy = suits[i];  // a copy: the lookup is by design string, not by address
    CKF(SameFix(FixFor(copy), kWant[i]), "FixFor(%s)", suits[i].design);
  }
  // A design not in the table (the synthetic suit's) gets the all-off row.
  SuitRecipe syn = suits[0];
  syn.design = "syn_su_a";
  const SuitFix& off = FixFor(syn);
  CK(off.t1 == T1Layout::kA && !off.wrist_w && !off.holder_palette_ref && off.neck == NeckHead::kNone &&
     off.port_chains == nullptr && !off.chain_head_on_neck && off.head_fit == HeadFit::kNone && !off.chain_rest_pull &&
     !off.hair_shapes);
  // Rows where grouping by girl and by design prefix disagree: vls_on_b is Tina's (layout A, no chains, unlike the vls
  // girl's three); vks_wi_b is Hitomi's (wrist, no neck, unlike the vks girl's four); vhe_on_c is Kokoro's (holder and
  // wrist, unlike Helena's four).
  auto by = [&](const char* d) -> const SuitFix& {
    for (const SuitRecipe& s : suits)
      if (SameStr(s.design, d)) return FixFor(s);
    return off;
  };
  const SuitFix& lsb = by("vls_on_b");
  CK(SameStr(lsb.design, "vls_on_b") && lsb.t1 == T1Layout::kA && lsb.port_chains == nullptr);
  const SuitFix& kwb = by("vks_wi_b");
  CK(SameStr(kwb.design, "vks_wi_b") && kwb.wrist_w && kwb.neck == NeckHead::kNone);
  const SuitFix& hoc = by("vhe_on_c");
  CK(SameStr(hoc.design, "vhe_on_c") && hoc.wrist_w && hoc.holder_palette_ref);
  const SuitFix& hod = by("vhe_on_d");
  CK(SameStr(hod.design, "vhe_on_d") && !hod.wrist_w && !hod.holder_palette_ref);
}

// ---------------------------------------------------------------------------------------------------------------------
// T1 wrist twist (X040 Task 3): synthetic suits built here from typed numbers (no game byte). Per side five objects
// whose index equals their node id: the forearm (two decls of different vertex counts, so the running vertex offset
// across decls matters), the hand, the upper arm (both without geometry: only their codes and node positions are read),
// the elbow skin on a node at the forearm bone's position (its vertices are copies of the forearm's 24-vertex elbow ring
// plus 6 of its own) and the band on a node at the hand bone's position (copies of the 24-vertex wrist ring plus 6). The
// forearm axis is skewed (not along x/y/z), L != 1, every node translation is non-zero; the vertices span ww = 0 and 1
// (rings, and two clipped vertices beyond them) and many interior values, none of them 0.5. Near-ring pairs: one vertex
// 5e-5 and one 2e-4 from an elbow ring vertex along +axis (the first is in the ring, the second is not), likewise toward
// -axis from a band ring vertex. The right side is not a mirror of the left (other interior values).
// The .cat's type-2 stream holds entries patch() must step over by its own length rule ((b >> 6) + 1 bytes: a 1-byte, a
// 2-byte and a 4-byte entry, and a B0 entry that the converter's ParseT2 refuses), a later duplicate 91 05 (the first
// occurrence wins) and a decoy type-2 section BEFORE the real one (the last type-2 record wins).

namespace tp = doa4::suitconv::tpr;
namespace sc = synth::conv;

struct V3 {
  double x, y, z;
};
V3 Add(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V3 Sub(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V3 Mul(V3 a, double k) { return {a.x * k, a.y * k, a.z * k}; }
double Len(V3 a) { return std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }
V3 Cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

enum class T1Cat { kA, kB, kNeither, kBoth, kMixed };
struct T1Opts {
  T1Cat cat = T1Cat::kA;
  bool drop_hand_code = false;   // no 90 05 entry (KeyError 0x9005)
  bool no_type2 = false;         // the stream sits in a type-4 section: no type-2 record
  bool align4 = false;           // the .tpr as BuildModel writes it (blob alignment 4): not patch()'s Build(1) round trip
  bool forearm_palette = false;  // the left forearm already has a palette
  bool small_elbow_ring = false; // the left elbow skin copies only 18 ring vertices: the ring holds 19 (< 20)
  bool band_is_elbow = false;    // the left band copies the ELBOW ring: s1 <= s0
  bool forearm_weights = false;  // the left forearm's decls already carry an F2 weight element
  // Fix 1 (np.clip on -0.0): the left forearm axis is (-1, -1, -1) * 0.125 (equal components, so (x, -x, 0) is exactly
  // perpendicular), its elbow ring sits behind the elbow joint (u -0.01 .. -0.03) plus 4 vertices o4 + (x, -x, 0) whose s is
  // exactly +0.0 (so s0 = +0.0), and the forearm gains a vertex AT the bone (d = +0 vector): its s is 0 * negative = -0.0,
  // so t = (-0.0 - 0.0) / span = -0.0 reaches the clip, which numpy turns into +0.0.
  bool zero_vertex = false;
};
struct T1Fixture {
  std::vector<uint8_t> tpr, cat;
};

struct T1Side {
  int fa, hd, ua, el, bd;           // object index = node id
  uint8_t c_fa, c_hd, c_ua, c_nb;   // the side's codes: forearm, hand, upper arm, new bone
  V3 o4, o5, ua_pos;
  std::vector<double> interior;     // positions along the forearm (0 = elbow joint, 1 = wrist joint)
};

// The 8 radial directions (exact: 0.6 / 0.8 pairs), no trig in a fixture.
constexpr double kDirs[8][2] = {{1, 0}, {0.6, 0.8}, {0, 1}, {-0.6, 0.8}, {-1, 0}, {-0.6, -0.8}, {0, -1}, {0.6, -0.8}};

V3 F(V3 v) { return {double(float(v.x)), double(float(v.y)), double(float(v.z))}; }  // a node position as BuildModel keeps it
sc::SVert Local(V3 world, V3 node) {  // float32 local coordinates of a model-space point, relative to a node position
  return {float(world.x - node.x), float(world.y - node.y), float(world.z - node.z), 0, 0};
}

void BuildT1Side(const T1Side& sd, bool left, const T1Opts& o, std::vector<sc::SNode>& nodes, std::vector<sc::SObj>& objs) {
  const V3 o4 = F(sd.o4), o5 = F(sd.o5);
  const V3 d = Sub(o5, o4);
  const V3 a = Mul(d, 1.0 / Len(d));
  V3 e1 = Cross(a, {0, 0, 1});
  e1 = Mul(e1, 1.0 / Len(e1));
  const V3 e2 = Cross(a, e1);
  auto at = [&](double u, int k, double r) {
    return Add(Add(o4, Mul(d, u)), Add(Mul(e1, r * kDirs[k][0]), Mul(e2, r * kDirs[k][1])));
  };
  std::vector<V3> elbow, band;
  const bool zero = left && o.zero_vertex;
  for (int k = 0; k < 8; ++k)
    for (double u : zero ? std::initializer_list<double>{-0.01, -0.02, -0.03} : std::initializer_list<double>{0.06, 0.05, 0.04})
      elbow.push_back(at(u, k, 0.03));  // elbow[0]: u 0.06 (zero: -0.01), the ring's far edge
  if (zero)
    for (double x : {0.02, -0.02, 0.015, -0.015}) elbow.push_back(Add(o4, {x, -x, 0.0}));  // s exactly +0.0
  for (int k = 0; k < 8; ++k)
    for (double u : {0.94, 0.95, 0.96}) band.push_back(at(u, k, 0.027));  // band[0]: u 0.94, the ring's near edge
  std::vector<V3> d0 = elbow, d1 = band;
  d0.push_back(Add(elbow[0], Mul(a, 5e-5)));  // in the elbow ring (5e-5 < 1e-4)
  d0.push_back(Add(elbow[0], Mul(a, 2e-4)));  // not in it
  d1.push_back(Sub(band[0], Mul(a, 5e-5)));   // in the band ring
  d1.push_back(Sub(band[0], Mul(a, 2e-4)));   // not in it
  const size_t half = sd.interior.size() / 2;
  for (size_t i = 0; i < sd.interior.size(); ++i)
    (i < half ? d0 : d1).push_back(at(sd.interior[i], int(i % 8), 0.024 + 0.0015 * double(i % 5)));
  d1.push_back(at(0.02, 1, 0.03));   // before the elbow ring: clipped to 0
  d1.push_back(at(0.985, 5, 0.027)); // beyond the band ring: clipped to 1
  if (zero) d0.push_back(o4);        // at the bone: t = -0.0 (the last vertex of decl 0)

  sc::SObj fa{sd.fa, {}, {}};
  if (left && o.forearm_palette) fa.palette = {uint16_t(sd.hd), uint16_t(sd.ua)};
  for (const auto* pts : {&d0, &d1}) {
    sc::SDecl dc;
    for (const V3& p : *pts) {
      sc::SVert v = Local(p, o4);
      v.w0 = 1.0f;
      v.w1 = 0.0f;
      dc.verts.push_back(v);
    }
    dc.weights = left && o.forearm_weights;
    fa.decls.push_back(dc);
  }
  // A ring vertex's model-space position as patch() reads the forearm (float32 local + the node's float32 position),
  // so a copy on the band's node lands within float rounding (~1e-8) of it.
  auto as_read = [&](V3 p) {
    const sc::SVert v = Local(p, o4);
    return V3{double(v.x) + o4.x, double(v.y) + o4.y, double(v.z) + o4.z};
  };
  sc::SObj el{sd.el, {}, {}}, bd{sd.bd, {}, {}};
  {
    sc::SDecl dc;
    const size_t n = left && o.small_elbow_ring ? 18 : elbow.size();
    for (size_t i = 0; i < n; ++i) dc.verts.push_back(Local(elbow[i], o4));
    for (int k = 0; k < 6; ++k) dc.verts.push_back(Local(at(-0.04, k, 0.031), o4));
    el.decls.push_back(dc);
  }
  {
    sc::SDecl dc;
    const std::vector<V3>& ring = left && o.band_is_elbow ? elbow : band;
    for (const V3& p : ring) dc.verts.push_back(Local(as_read(p), o5));
    for (int k = 0; k < 6; ++k) dc.verts.push_back(Local(at(1.04, k, 0.026), o5));
    bd.decls.push_back(dc);
  }
  objs.push_back(fa);
  objs.push_back(el);
  objs.push_back(bd);
  nodes.push_back({sd.fa, float(sd.o4.x), float(sd.o4.y), float(sd.o4.z), 0});
  nodes.push_back({sd.hd, float(sd.o5.x), float(sd.o5.y), float(sd.o5.z), 0});
  nodes.push_back({sd.ua, float(sd.ua_pos.x), float(sd.ua_pos.y), float(sd.ua_pos.z), 0});
  nodes.push_back({sd.el, float(sd.o4.x), float(sd.o4.y), float(sd.o4.z), 0});
  nodes.push_back({sd.bd, float(sd.o5.x), float(sd.o5.y), float(sd.o5.z), 0});
}

T1Fixture MakeT1(const T1Opts& o) {
  const T1Side L{1, 2, 3, 4, 5, 0x04, 0x05, 0x08, 0x20, {0.21, 1.37, 0.05}, {0.43, 1.18, 0.11}, {0.05, 1.50, 0.02},
                 {0.0731, 0.1187, 0.1642, 0.2093, 0.2555, 0.3018, 0.3466, 0.3921, 0.4389, 0.4847, 0.5312, 0.5768,
                  0.6227, 0.6684, 0.7141, 0.7598, 0.8059, 0.8513, 0.8972, 0.9277, 0.1409, 0.2871, 0.4123, 0.6913}};
  const T1Side R{6, 7, 8, 9, 10, 0x0A, 0x0B, 0x0E, 0x21, {-0.23, 1.36, 0.06}, {-0.44, 1.16, 0.13}, {-0.06, 1.49, 0.03},
                 {0.0812, 0.1333, 0.1957, 0.2479, 0.3102, 0.3625, 0.4247, 0.4871, 0.5393, 0.6016, 0.6539, 0.7162,
                  0.7685, 0.8308, 0.8831, 0.9154, 0.2219, 0.5677}};
  std::vector<sc::SNode> nodes{{0, 0, 0, 0, 0}};
  std::vector<sc::SObj> objs;
  T1Side Lz = L;
  if (o.zero_vertex) Lz.o4 = {0.25, 1.5, 0.0625}, Lz.o5 = {0.125, 1.375, -0.0625};  // o5 - o4 = (-0.125, -0.125, -0.125)
  BuildT1Side(Lz, true, o, nodes, objs);
  BuildT1Side(R, false, o, nodes, objs);
  std::sort(nodes.begin() + 1, nodes.end(), [](const sc::SNode& a, const sc::SNode& b) { return a.id < b.id; });
  T1Fixture f;
  const std::vector<uint8_t> m = sc::BuildModel(nodes, objs, 11);
  f.tpr = o.align4 ? m : tp::Xpr::Parse(m).Build(1);

  std::vector<uint8_t> s{0x10, 0x40, 0x07, 0xB0, 0x01, 0x02};  // 1-, 2- and 3-byte entries patch() steps over
  auto e3 = [&](uint8_t a, uint8_t b, int c) { s.insert(s.end(), {a, b, uint8_t(c)}); };
  for (const T1Side* sd : {&L, &R}) {
    const bool left = sd == &L;
    const bool a_op = o.cat == T1Cat::kA || o.cat == T1Cat::kBoth || (o.cat == T1Cat::kMixed && left);
    const bool b_op = o.cat == T1Cat::kB || o.cat == T1Cat::kBoth || (o.cat == T1Cat::kMixed && !left);
    if (a_op) e3(0x90, sd->c_fa, sd->fa);
    if (b_op) e3(0x91, sd->c_nb, sd->fa);
    if (!(left && o.drop_hand_code)) e3(0x90, sd->c_hd, sd->hd);
    e3(0x90, sd->c_ua, sd->ua);
    e3(0x91, sd->c_fa, sd->el);
    e3(0x91, sd->c_hd, sd->bd);
  }
  s.insert(s.end(), {0xD0, 0x00, 0x12, 0x03});  // a 4-byte entry
  e3(0x91, 0x05, 3);                            // a later 91 05: the first occurrence (the band, object 5) wins
  s.push_back(0);
  if (o.no_type2)
    f.cat = sc::BuildCat({{4, s}});
  else
    f.cat = sc::BuildCat({{2, {0x90, 0x05, 0x01, 0x00}}, {2, s}});  // the decoy type-2 section comes first
  return f;
}

std::string Sha1(const std::vector<uint8_t>& b) { return doa4::gamefiles::Sha1Hex(b.data(), b.size()); }

// The forearm object's weight words in the patched .tpr: for each decl, each vertex's F2 element (two u32: slot 0,
// slot 1). Empty when the file cannot be read that way (nothing here throws).
std::vector<uint32_t> ForearmWeights(const std::vector<uint8_t>& tpr, size_t obj) {
  std::vector<uint32_t> w;
  try {
    const tp::Xpr x = tp::Xpr::Parse(tpr);
    const auto u = x.OfType(tp::MakeFourcc("USER"));
    const auto vbr = x.OfType(tp::MakeFourcc("VBUF"));
    if (u.size() < 4) return {};
    const auto geo = tp::ParseMdlGeo(x.res[u[1]].blob);
    if (obj >= geo.size()) return {};
    const doa4::suitconv::be::Reader r(x.data);
    for (const tp::Decl& dc : geo[obj].decls) {
      int64_t off = -1;
      for (const tp::DeclElem& e : dc.elems)
        if (e.a == 0 && e.e == 1) off = e.b;
      if (off < 0 || dc.Vb() >= vbr.size()) return {};
      const auto [base, size] = tp::BufSpan(x.res[vbr[dc.Vb()]].blob);
      (void)size;
      for (uint32_t j = 0; j < dc.head[5]; ++j) {
        const int64_t p = int64_t(base) + int64_t(j) * dc.Stride() + off;
        w.push_back(r.U32(p));
        w.push_back(r.U32(p + 4));
      }
    }
  } catch (const std::exception&) {
    return {};
  }
  return w;
}

// The pins: t1_pins.py (doax2_work/oracle_040_t1ref/tools, interpreter E, the frozen snapshot's patch()) run on the
// bytes this file's MakeT1 writes when DOA4_SUITCONV_DUMP_DIR is set. The input SHA-1s are a precondition: the pins
// describe exactly these inputs.
// Run 2026-12-01 (log np_runs/x040/task3/t1_pins.log): rings 25/25 per side, s0 0.06 < s1 0.94; over the 150 vertices (46
// interior) a float32 subtraction float32(1) - float32(ww) differs from the right bytes on 18, truncation instead of
// rounding on 22, swapped slots on 150.
constexpr const char* kT1InTprA = "cc7f6f6d83396899749fe9e51cf2d4b7ad8ef06d";
constexpr const char* kT1InCatA = "607c5bff5d9002e9cee1313624280619fb6b5299";
constexpr const char* kT1InCatB = "7b605cbf712b9fccdd764d9fec70b6e4a1ad220f";
constexpr const char* kT1OutTpr = "a0cdd08ec131ff7aaa562adca7d9d6ed54107319";  // layout A and layout B give the same .tpr
constexpr const char* kT1OutCatA = "7b605cbf712b9fccdd764d9fec70b6e4a1ad220f";  // = the layout-B input .cat
// forearm object 1: (slot 0, slot 1) per vertex, decl order (78 vertices)
const uint32_t kT1LeftW[] = {
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f7fda5au, 0x3a1699d8u, 0x3f7c3c95u, 0x3c70daa8u, 0x3f6ef754u, 0x3d884563u,
    0x3f61b985u, 0x3df233d8u, 0x3f549983u, 0x3e2d99f2u, 0x3f47278eu, 0x3e6361c8u, 0x3f39ae26u, 0x3e8ca3b4u,
    0x3f2ca47eu, 0x3ea6b704u, 0x3f1f66afu, 0x3ec132a2u, 0x3f11c807u, 0x3edc6ff3u, 0x3f0473deu, 0x3ef71843u,
    0x3eedd71fu, 0x3f091471u, 0x3ed34c9cu, 0x3f1659b2u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x3a1699edu, 0x3f7fda5au,
    0x3eb89565u, 0x3f23b54eu, 0x3e9dfbfau, 0x3f310203u, 0x3e836290u, 0x3f3e4eb8u, 0x3e51924cu, 0x3f4b9b6du,
    0x3e1be845u, 0x3f5905efu, 0x3dce1dabu, 0x3f663c4bu, 0x3d4681a7u, 0x3f7397e6u, 0x3c61f426u, 0x3f7c782fu,
    0x3f688166u, 0x3dbbf4cfu, 0x3f3df551u, 0x3e84155eu, 0x3f1985c2u, 0x3eccf47bu, 0x3e90a7d2u, 0x3f37ac17u,
    0x3f800000u, 0x00000000u, 0x00000000u, 0x3f800000u,
};
// forearm object 6 (72 vertices)
const uint32_t kT1RightW[] = {
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u,
    0x3f800000u, 0x00000000u, 0x3f7fda8au, 0x3a15d68eu, 0x3f79e110u, 0x3cc3ddfcu, 0x3f6ab78eu, 0x3daa438eu,
    0x3f588eb0u, 0x3e1dc541u, 0x3f495dbbu, 0x3e5a8916u, 0x3f373c4fu, 0x3e918761u, 0x3f2803e7u, 0x3eaff832u,
    0x3f15e9efu, 0x3ed42c22u, 0x3f03c110u, 0x3ef87de0u, 0x3ee92037u, 0x3f0b6fe5u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u, 0x00000000u, 0x3f800000u,
    0x3a15d54eu, 0x3f7fda8bu, 0x3ec4dd60u, 0x3f1d9150u, 0x3ea66c90u, 0x3f2cc9b8u, 0x3e8229b9u, 0x3f3eeb24u,
    0x3e4771cfu, 0x3f4e238cu, 0x3dfdd843u, 0x3f6044f8u, 0x3d841502u, 0x3f6f7d60u, 0x3ce387b3u, 0x3f78e3c2u,
    0x3f50eec2u, 0x3e3c44f9u, 0x3ed8988cu, 0x3f13b3bau, 0x3f800000u, 0x00000000u, 0x00000000u, 0x3f800000u,
};

void DumpT1(const char* name, const T1Fixture& f) {
  const char* dir = std::getenv("DOA4_SUITCONV_DUMP_DIR");
  if (!dir || !*dir) return;
  for (const auto& [ext, b] : {std::pair{".tpr", &f.tpr}, std::pair{".cat", &f.cat}}) {
    std::ofstream out(std::filesystem::path(dir) / (std::string("t1_") + name + ext), std::ios::binary);
    out.write(reinterpret_cast<const char*>(b->data()), std::streamsize(b->size()));
  }
  std::printf("t1: dumped t1_%s.tpr/.cat to %s\n", name, dir);
}

bool Has(const std::string& s, const char* part) { return s.find(part) != std::string::npos; }

void TestT1LayoutDetect() {
  Group("t1_layout_detect");
  const struct {
    T1Cat cat;
    const char* name;
    std::optional<T1Layout> want;
    const char* why;
  } rows[] = {
      {T1Cat::kA, "A (90 04 / 90 0a)", T1Layout::kA, nullptr},
      {T1Cat::kB, "B (91 20 / 91 21, no 90 04 / 90 0a)", T1Layout::kB, nullptr},
      {T1Cat::kNeither, "neither", std::nullopt, "side 0x04: neither layout"},
      {T1Cat::kBoth, "both on a side", std::nullopt, "side 0x04: both layouts"},
      {T1Cat::kMixed, "A left, B right", std::nullopt, "sides differ"},
  };
  for (const auto& r : rows) {
    T1Opts o;
    o.cat = r.cat;
    const T1Fixture f = MakeT1(o);
    std::string why;
    const auto got = wrist::DetectT1Layout(f.cat, &why);
    CKF(got == r.want, "%s: detected %d, want %d (%s)", r.name, got ? int(*got) : -1, r.want ? int(*r.want) : -1, why.c_str());
    if (r.why) CKF(Has(why, r.why), "%s: reason '%s', want '%s'", r.name, why.c_str(), r.why);
  }
  {  // no type-2 map
    T1Opts o;
    o.no_type2 = true;
    std::string why;
    CKF(!wrist::DetectT1Layout(MakeT1(o).cat, &why) && Has(why, "no type-2 map"), "no type-2: '%s'", why.c_str());
  }
}

void TestT1WeightFormula() {
  Group("t1_weight_formula");
  const T1Fixture a = MakeT1({});
  T1Opts ob;
  ob.cat = T1Cat::kB;
  const T1Fixture b = MakeT1(ob);
  DumpT1("A", a);
  DumpT1("B", b);
  CKF(Sha1(a.tpr) == kT1InTprA && Sha1(b.tpr) == kT1InTprA, "fixture .tpr %s (pinned %s)", Sha1(a.tpr).c_str(), kT1InTprA);
  CKF(Sha1(a.cat) == kT1InCatA, "fixture A .cat %s (pinned %s)", Sha1(a.cat).c_str(), kT1InCatA);
  CKF(Sha1(b.cat) == kT1InCatB, "fixture B .cat %s (pinned %s)", Sha1(b.cat).c_str(), kT1InCatB);
  {
    std::vector<uint8_t> t = a.tpr, c = a.cat;
    std::string why;
    const bool ok = wrist::TwistWrists(t, c, T1Layout::kA, &why);
    CKF(ok, "layout A refused: %s", why.c_str());
    CKF(Sha1(t) == kT1OutTpr, "A .tpr %s (pinned %s)", Sha1(t).c_str(), kT1OutTpr);
    CKF(Sha1(c) == kT1OutCatA, "A .cat %s (pinned %s)", Sha1(c).c_str(), kT1OutCatA);
    std::vector<size_t> diff;
    for (size_t i = 0; i < c.size() && i < a.cat.size(); ++i)
      if (c[i] != a.cat[i]) diff.push_back(i);
    CKF(c.size() == a.cat.size() && diff.size() == 4 && c[diff[0]] == 0x91 && c[diff[1]] == 0x20 && c[diff[2]] == 0x91 &&
            c[diff[3]] == 0x21,
        "A .cat: %zu bytes changed (want 90 04 -> 91 20, 90 0a -> 91 21)", diff.size());
    const auto wl = ForearmWeights(t, 1), wr = ForearmWeights(t, 6);
    CKF(wl.size() == std::size(kT1LeftW), "left forearm: %zu weight words, pinned %zu", wl.size(), std::size(kT1LeftW));
    CKF(wr.size() == std::size(kT1RightW), "right forearm: %zu weight words, pinned %zu", wr.size(), std::size(kT1RightW));
    int bad_l = 0, bad_r = 0;
    for (size_t i = 0; i < wl.size() && i < std::size(kT1LeftW); ++i)
      if (wl[i] != kT1LeftW[i] && bad_l++ < 3) std::printf("  left word %zu: %08x, pinned %08x\n", i, wl[i], kT1LeftW[i]);
    for (size_t i = 0; i < wr.size() && i < std::size(kT1RightW); ++i)
      if (wr[i] != kT1RightW[i] && bad_r++ < 3) std::printf("  right word %zu: %08x, pinned %08x\n", i, wr[i], kT1RightW[i]);
    CKF(bad_l == 0 && bad_r == 0, "weight words differ from the pins: left %d, right %d", bad_l, bad_r);
    std::printf("t1_weight_formula: layout A: %s; %zu + %zu weight words\n", why.c_str(), wl.size(), wr.size());
  }
  {
    std::vector<uint8_t> t = b.tpr, c = b.cat;
    std::string why;
    const bool ok = wrist::TwistWrists(t, c, T1Layout::kB, &why);
    CKF(ok, "layout B refused: %s", why.c_str());
    CKF(Sha1(t) == kT1OutTpr, "B .tpr %s (pinned %s, the same as A's)", Sha1(t).c_str(), kT1OutTpr);
    CKF(c == b.cat, "B .cat changed (layout B keeps the draw op)");
  }
}

// Fix 1 (ledger X040-R25): the vertex at the bone. The port's plain dot gives s = -0.0 there (three -0.0 products), so
// t = (-0.0 - 0.0) / span = -0.0 reaches the clip, which must give +0.0 as numpy 1.26.3's np.clip does for every t <= 0
// (interpreter E: np_runs/x040/task3/fix1/clip_zero.log). (numpy's own matmul already gives s = +0.0 there; the weight words
// are (1.0f, +0.0f) either way.) Pins from t1_pins_zero.py (the snapshot's patch() on the bytes MakeT1 writes here, log
// np_runs/x040/task3/fix1/t1_pins_zero.log).
constexpr const char* kT1ZeroInTpr = "3b5d520b2b8e712812248878c68660bb7b190c40";
constexpr const char* kT1ZeroOutTpr = "d558074ce8ee19759b9b01cfda39cc89f9283459";
constexpr size_t kT1ZeroVertex = 42;  // decl 0's last vertex: 28 ring + 2 near + 12 interior before it

void TestT1ClipNegativeZero() {
  Group("t1_clip_negative_zero");
  T1Opts oz;
  oz.zero_vertex = true;
  const T1Fixture z = MakeT1(oz);
  DumpT1("Z", z);
  CKF(Sha1(z.tpr) == kT1ZeroInTpr, "fixture Z .tpr %s (pinned %s)", Sha1(z.tpr).c_str(), kT1ZeroInTpr);
  std::vector<uint8_t> t = z.tpr, c = z.cat;
  std::string why;
  CKF(wrist::TwistWrists(t, c, T1Layout::kA, &why), "refused: %s", why.c_str());
  CKF(Sha1(t) == kT1ZeroOutTpr, "Z .tpr %s (pinned %s)", Sha1(t).c_str(), kT1ZeroOutTpr);
  const auto w = ForearmWeights(t, 1);
  const bool have = w.size() > 2 * kT1ZeroVertex + 1;
  CKF(have && w[2 * kT1ZeroVertex] == 0x3f800000u && w[2 * kT1ZeroVertex + 1] == 0x00000000u,
      "vertex at the bone: weights %08x %08x (want 3f800000 00000000: np.clip gives +0.0)", have ? w[2 * kT1ZeroVertex] : 0u,
      have ? w[2 * kT1ZeroVertex + 1] : 0u);
  std::printf("t1_clip_negative_zero: %s; vertex %zu weights %08x %08x\n", why.c_str(), kT1ZeroVertex,
              have ? w[2 * kT1ZeroVertex] : 0u, have ? w[2 * kT1ZeroVertex + 1] : 0u);
}

// Review Minor 3: the hook's route without real data: TwistPass throws ConvertError carrying "wrist twist: " + the reason,
// and leaves the files as they were.
void TestT1PassThrows() {
  Group("t1_pass_throws");
  const T1Fixture a = MakeT1({});
  std::vector<uint8_t> t = a.tpr, c = a.cat;
  SuitFix fix{"syn", T1Layout::kB, false, false, NeckHead::kNone, nullptr, false, HeadFit::kNone, false, false};
  std::string what = "(no throw)";
  try {
    wrist::TwistPass(fix, t, c);
  } catch (const ConvertError& e) {
    what = e.what();
  }
  CKF(what == "wrist twist: side 0x04: layout A, the fix table says B", "what '%s'", what.c_str());
  CKF(t == a.tpr && c == a.cat, "files changed");
  fix.t1 = T1Layout::kA;
  bool threw = false;
  try {
    wrist::TwistPass(fix, t, c);
  } catch (const ConvertError&) {
    threw = true;
  }
  CKF(!threw && Sha1(t) == kT1OutTpr, "kA: threw %d, .tpr %s", int(threw), Sha1(t).c_str());
}

void TestT1Refusals() {
  Group("t1_refusals");
  const struct {
    const char* name;
    T1Opts o;
    T1Layout expect;
    const char* why;
  } rows[] = {
      {"neither layout", {T1Cat::kNeither}, T1Layout::kA, "side 0x04: neither layout"},
      {"both layouts", {T1Cat::kBoth}, T1Layout::kA, "side 0x04: both layouts"},
      {"A left, B right", {T1Cat::kMixed}, T1Layout::kA, "side 0x0a: layout B, the fix table says A"},
      {"A given kB", {T1Cat::kA}, T1Layout::kB, "side 0x04: layout A, the fix table says B"},
      {"B given kA", {T1Cat::kB}, T1Layout::kA, "side 0x04: layout B, the fix table says A"},
      {"no 90 05", {T1Cat::kA, true}, T1Layout::kA, "missing code 0x9005"},
      {"no type-2 map", {T1Cat::kA, false, true}, T1Layout::kA, "no type-2 map"},
      {"tpr not Build(1)", {T1Cat::kA, false, false, true}, T1Layout::kA, "tpr round trip"},
      {"forearm skinned", {T1Cat::kA, false, false, false, true}, T1Layout::kA, "side 0x04: forearm already skinned"},
      {"elbow ring 19", {T1Cat::kA, false, false, false, false, true}, T1Layout::kA, "side 0x04: ring counts 19/25"},
      {"band on the elbow ring", {T1Cat::kA, false, false, false, false, false, true}, T1Layout::kA,
       "side 0x04: elbow ring is not before the band ring"},
      {"weights present", {T1Cat::kA, false, false, false, false, false, false, true}, T1Layout::kA,
       "side 0x04: weights already present"},
  };
  for (const auto& r : rows) {
    const T1Fixture f = MakeT1(r.o);
    std::vector<uint8_t> t = f.tpr, c = f.cat;
    std::string why;
    const bool ok = wrist::TwistWrists(t, c, r.expect, &why);
    CKF(!ok && Has(why, r.why), "%s: %s, reason '%s', want '%s'", r.name, ok ? "accepted" : "refused", why.c_str(), r.why);
    CKF(t == f.tpr && c == f.cat, "%s: the files changed on a refusal", r.name);
  }
  std::printf("t1_refusals: %zu rows\n", std::size(rows));
}

}  // namespace

// Runs this file's groups; adds their counts to *checks and *failures.
void RunFixesGroups(int* checks, int* failures) {
  g_checks = 0;
  g_failures = 0;
  TestFixTableShape();
  TestFixForLookup();
  TestT1LayoutDetect();
  TestT1WeightFormula();
  TestT1Refusals();
  TestT1ClipNegativeZero();
  TestT1PassThrows();
  std::printf("suitconv_fixes: %d checks, %d failures\n", g_checks, g_failures);
  *checks += g_checks;
  *failures += g_failures;
}
