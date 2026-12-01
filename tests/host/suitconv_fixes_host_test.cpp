// Host test for the 0.4.0 converter fixes (Level::kX040): the per-suit fix table (doa4_suitconv_recipe.h SuitFixes,
// FixFor) and, from Task 3 on, the oracle groups of the passes (src/doa4_suitconv_wrist/_neck/_chains/_hair.cpp).
// Linked into suitconv_convert_host_test.exe by run_suitconv_convert_test.bat; its groups run from that test's main
// through RunFixesGroups, which adds its check and failure counts to the convert test's summary line.
//
// Groups: fix_table_shape (34 rows in Suits() order, each row equal to the one written out below by design, and the
// per-flag counts), fix_for_lookup (lookup by design string, a copied SuitRecipe finds its row, an unknown design gets
// the all-off row, and the rows where grouping by girl and by design prefix disagree).

#include "../../src/doa4_suitconv_recipe.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <string>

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

}  // namespace

// Runs this file's groups; adds their counts to *checks and *failures.
void RunFixesGroups(int* checks, int* failures) {
  g_checks = 0;
  g_failures = 0;
  TestFixTableShape();
  TestFixForLookup();
  std::printf("suitconv_fixes: %d checks, %d failures\n", g_checks, g_failures);
  *checks += g_checks;
  *failures += g_failures;
}
