// Suit converter (X040 Task 6): the neck cover, rules N3 and N4 (--neck-cover <head> --neck-top-snap), a port of the
// frozen snapshot's convert.find_neck_copy (convert.py:484-512) and neck_cover.py (keep_head_footprint, head_piece, _ray_r,
// _trim_copy, _open_loops, top_snap, cover). Two hooks in ConvertSuit, both at Level::kX040 on a fix-table neck suit only
// (FixFor(suit).neck != NeckHead::kNone), in convert.main's order:
//   1. right after the suit parts and their textures (convert.py:1616-1626, before carry_head, the N2 ring and the
//      accessories): FindNeckCopy, CarryRefDecl, KeepHeadFootprint, then the part and its textures are appended;
//   2. right after build_objects (convert.py:1712-1715, before weld / bust / cloth / waist / hands): Cover.
// The head part (DOA4 kasAA or ayaAA) comes from SuitInputs::neck_head_tpr. The report text is not ported.
//
// Numerics (X040 Task 1 census, CENSUS.md rows 1-13): np.argsort = num::NpArgsort; Python round(v, 4) and round(ang, 3) =
// num::PyRoundDigits; int(round(c * 10000)) = num::RoundHalfEven; np.interp = num::NpInterp; np.arange = num::NpArange;
// np.sin / np.cos = num::Sin / num::Cos; np.arctan2 = num::Atan2; np.hypot = std::sqrt(x*x + y*y); np.degrees(x) =
// x * (180.0 / pi); np.cross = a1*b2 - a2*b1 per component; q @ d = (q0*d0 + q1*d1) + q2*d2; .sum(1) = NpSumLastAxis;
// .mean() = NpMean1D; norm(axis=1) = sqrt(NpSumLastAxis(x*x)); the float `%` of an ndarray = numpy's npy_remainder.
// Dicts keep insertion order; sorted() is stable and max() first-wins, as in Python. Pure C++.

#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

#include "doa4_suitconv_core.h"

namespace doa4::suitconv::neck {

// find_neck_copy(ref, head, report, main_max): the reference (object, decl) holding the most of the head part's neck
// piece positions (rounded to 0.1 mm, round(v, 4)). Asserts as the Python does.
std::pair<int64_t, int64_t> FindNeckCopy(const core::Model& ref, const core::Model& head, int64_t main_max);

// keep_head_footprint(part, head, own, report): cuts a carried reference decl to the triangles whose three vertices sit on
// head-piece positions, as (a, b, c, 0xFFFF) groups; marks the part as the head-piece copy (Python's src suffix).
void KeepHeadFootprint(core::Part& part, const core::Model& head, const core::Vec3& own);

// cover(objects, bind4, neck_oid, head, suit, report, snap_top=...): rule N4 (top snap) when snap_top, then rule N3's push
// of every converted vertex out over the head piece, then _trim_copy. suit may be null (Python's suit=None).
void Cover(std::vector<std::optional<core::Object>>& objects, const core::PyDict<int64_t, core::Vec3>& bind4,
           int64_t neck_oid, const core::Model& head, const core::Model* suit, bool snap_top);

// ---------------------------------------------------------------- TEST ONLY seams (task-6-s5-audit.md items 4, 11)
// np.argsort(ra) of the head piece's top ring angles (neck_cover.py:247): num::NpArgsort.
std::vector<int64_t> RingOrder(std::span<const double> ang);
// ring_at's height half (neck_cover.py:249-252): np.interp(a, [ra - 2pi, ra, ra + 2pi], np.tile(ry, 3)).
double RingAt(std::span<const double> ra, std::span<const double> ry, double a);
// int(round(c * 10000)) (neck_cover.py:40, 41, 136, 150, 157, 201, 287, 296): RoundHalfEven of the double product.
int64_t Key4(double c);
// round(ang, 3), the rim cache key (neck_cover.py:323): PyRoundDigits(ang, 3).
double RimKey(double ang);
// round(v, 4), find_neck_copy's position key (convert.py:493): PyRoundDigits(v, 4).
double PosKey(double v);
// _open_loops(P, T) (neck_cover.py:196-229): open boundary loops (welded position indices, in Python's order) and the
// welded positions.
struct Loops {
  std::vector<std::vector<int64_t>> loops;
  std::vector<core::Vec3> pos;
};
Loops OpenLoops(std::span<const core::Vec3> P, std::span<const std::array<int64_t, 3>> T);

}  // namespace doa4::suitconv::neck
