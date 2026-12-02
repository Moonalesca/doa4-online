// Suit converter (X040 Task 7a): rule T1, the suit's own kind-1 swing chains carried to the converted .cat +8 (--port-chains,
// --chain-rest-pull), a port of the frozen snapshot's chain_port.py (read_doax2, prep, build, port_shapes, merge; snapshot
// physics_spike/scripts/chain_port.py). Three hooks in ConvertSuit at Level::kX040 on a fix-table chain suit, in
// convert.main's order (convert.py:1779-1784, 2017-2030):
//   1. Prep right after W2 and before encode_objects: finds each chain's converted part (rule A1's part), moves a part that
//      sits in a skinned object to the rigid object of the chain's bone, places it rigidly (local origin at the A1 map's
//      image of the pivot), makes it writable, and moves the seam partners of other parts onto it;
//   2. Build after build_cat: the physics section for .cat +8 (records, shape lists, B / C / D / E blocks);
//   3. MergeHead before attach, only when rule H1 carried a head physics section (Tina): the chains join its directory.
// Task 7a gates the pass off for the suits with a head_fit (vks_cs_a, vcr_cs_g: X040-R39), which Task 7b adds with H2 and
// --chain-head-on-neck (Part.head_T is not ported here).
//
// Not ported (report text only, as neck.h): _profile, _inside, depth / near / desc, the skin2 / skin4 gather
// (convert.py:2021-2025), reach and max(reaches), every report.append, _translation's mean (it feeds the report only).
// Dropped with its reason (ledger X040-R18): _rigid_fit (np.linalg.svd / det) and its assert (chain_port.py:144-148). It
// only checks that DOAX2's object origin is the chain pivot; it changes no byte, and a port without SVD cannot run it.
// Every other assert stays and fails the suit at stage "chains" with the rule's text: :40, :52, :67, :95, :101, :112,
// :156, :247, :325, :362, :365, :380, :382, :476, :477, and _translation's raise (:221-228, without the lstsq text).
//
// Numerics (census CENSUS.md rows 1-3, 5, 12, 13, 16-21): the anchor `sum(wt * maps[bb](piv0))` is plain sequential from
// +0.0 (Python's sum starts at the int 0); `np.round(u / norm, 3)` = num::NpRoundDecimals; the no-axis norm =
// sqrt(num::NpDotFused); norm(J, axis=0) = sqrt of NpSumAxis0 of the squares; r4.mean() = NpMean1D; `.sum(2)` of the
// seam distances = NpSumLastAxis; np.argmin = num::NpArgmin (first tied index); np.hypot (an assert input only) =
// sqrt(x*x + y*y); _jac adds `p[j] + e * eye[i][j]` to every coordinate (a -0.0 becomes +0.0 on the + side). The C blocks
// are copied as their 16 raw bytes (Python unpacks and repacks float32 values: the same bits, -0.0 included, for every
// value but a signalling NaN, which the Python would quiet). Pure C++.

#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

#include "doa4_suitconv_core.h"
#include "doa4_suitconv_tpr.h"

namespace doa4::suitconv::chains {

// --chain-rest-pull 0 0.10 -0.02 (flags.tsv, vco_cs_i; argparse type=float of each word): the fix table's chain_rest_pull.
inline constexpr core::Vec3 kRestPull{0.0, 0.10, -0.02};

// One kind-1 chain of the DOAX2 .cat (read_doax2's dict), plus what prep adds to it.
struct Chain {
  std::vector<uint8_t> rec;                                // the 0x68 record bytes
  int64_t record = 0;                                      // its offset from the table base
  int joints = 0, bone = 0;                                // +0, +1
  int64_t obj = 0;                                         // B target word & 0x0FFF
  std::vector<std::vector<std::array<uint8_t, 16>>> blocks;  // C: per joint its vec4 words, verbatim (no terminator)
  std::vector<std::vector<uint32_t>> words;                // D: per vertex its word and seam duplicates, bit 0 cleared
  int64_t shape_list = 0;                                  // A - base
  std::vector<std::vector<uint8_t>> shapes;                // A: the 0x1C-byte entries before the 0xFF one
  // prep: k_src -> (k, part), ascending k_src (Python's kmap in sorted k_src order); the frame object; head_ok
  std::vector<std::pair<int64_t, std::pair<int64_t, core::Part*>>> kmap;
  int64_t frame = 0;
  bool head_ok = false;
};
struct PlanEntry {
  Chain c;
  int64_t oid = 0, k = 0;
  core::Part* p = nullptr;
};
using Plan = std::vector<PlanEntry>;

// read_doax2(cat): the kind-1 chains of a DOAX2 suit .cat (tdpack table at .cat +8).
std::vector<Chain> ReadDoax2(std::span<const uint8_t> cat);

// prep(suit, objects, report, only, maps, chan2id, body, head_on_neck). `only` is the fix table's port_chains: "" = the
// bare flag (every chain), else a comma list of DOAX2 object ids (empty items skipped). nullopt = Python's None (no .cat,
// no tdpack offset, or no kind-1 chain).
std::optional<Plan> Prep(const core::Model& suit, std::vector<std::optional<core::Object>>& objects, const char* only,
                         const core::Maps& maps, const core::PyDict<int64_t, int64_t>& chan2id, const core::Model& body,
                         bool head_on_neck);

// build(plan, objects, geos, bind4, chan2id, body, maps, ..., rest_pull): the .cat +8 section (offsets from its start).
// rest_pull writes kRestPull at +0x24 of every record.
std::vector<uint8_t> Build(const Plan& plan, const std::vector<std::optional<core::Object>>& objects,
                           const std::vector<tpr::ObjGeo>& geos, const core::PyDict<int64_t, core::Vec3>& bind4,
                           const core::PyDict<int64_t, int64_t>& chan2id, const core::Model& body, const core::Maps& maps,
                           bool rest_pull);

// merge(head_section, chain_section, ref_cat) (Tina: rule H1's head physics plus the chains): one section.
std::vector<uint8_t> MergeHead(std::span<const uint8_t> head, std::span<const uint8_t> chain,
                               std::span<const uint8_t> ref_cat);

// ---------------------------------------------------------------- TEST ONLY seams (task-7a-s5-audit.md item 3)
// The shape-list key's side: np.round(unit, 3) per component (NpRoundDecimals); keys compare by value (-0.0 == 0.0).
core::Vec3 GroupKeyOf(const core::Vec3& unit);
// sum(wt * np.array(maps[bb](piv0)) for bb, wt in blend): sequential from +0.0, one add per term (census row 16).
core::Vec3 AnchorSum(const core::Blend& blend, const core::Maps& maps, const core::Vec3& piv0);
// The record header build() writes: the pivot at +0x14 and, with rest_pull, kRestPull at +0x24 (float32 each).
void WriteRecordHeader(std::vector<uint8_t>& rec, const core::Vec3& piv, bool rest_pull);

}  // namespace doa4::suitconv::chains
