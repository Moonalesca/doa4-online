// Suit converter (X040): the wrist fixes of the 0.4.0 converter (T1 wrist twist on every suit; the W sleeve, hand tuck
// and hand pose fade where the suit's SuitFix row has wrist_w). Run by ConvertSuit at Level::kX040 only. T1 alone runs
// on the two finished files (step "t1", last); the W sleeve (W2) runs mid-pipeline at step "w2", the tuck (W3) inside
// "hands_prep" and the fade (W4) inside "hands_build" (see W2 below and doa4_suitconv_hands.h). Pure C++.
//
// T1 (X040 Task 3) is a port of patch() in the frozen oracle snapshot's fixes_w/wrist_twist_w.py (doax2_work/oracle_040/
// scripts_snapshot; the snapshot's tpr.py is the recipe tpr.py this converter's tpr port names). Per side (left: forearm
// 0x04, hand 0x05, upper arm 0x08, new bone 0x20; right: 0x0A, 0x0B, 0x0E, 0x21) the forearm object gets an F2 weights
// element (slot 1 = 0 on the elbow-skin ring, 1 on the band ring, linear in the position along the elbow-to-wrist axis
// between them, clipped to [0, 1]), its vertex buffers are copied with the weights appended to each vertex, and its
// palette becomes [hand, upper arm]. Layout A (forearm drawn 90 04 / 90 0a) rewrites that draw op to 91 20 / 91 21;
// layout B (already drawn 91 20 / 91 21, rigid) leaves the .cat as it is.
//
// Differences from the Python, all on inputs the 58 suits never have: the layout is checked per side against the fix
// table's expectation (Python takes whatever each side holds); every Python assert, KeyError and IndexError is a false
// return with a fixed reason instead of an exception; a read past a buffer is refused where a Python slice would come back
// short; a NaN position along the axis is refused (Python would write NaN weights).

#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include "doa4_suitconv_core.h"
#include "doa4_suitconv_recipe.h"

namespace doa4::suitconv::wrist {

// ---- W2 wrist sleeve (X040 Task 4): a port of sleeve_wrists in the snapshot's physics_spike/scripts/wrist_backing.py:132
// (WB:n below). Mid-pipeline, not a pass over the finished files: ConvertSuit runs it at kX040 on a wrist_w suit after
// PrepHands (the W3 tuck) and before EncodeObjects (Python: prep_hands, sleeve_wrists, chain_port.prep, encode_objects),
// as step "w2". The hand tuck (W3) and the pose fade (W4) are hands::HandOptions (doa4_suitconv_hands.h).
//
// The flag line of every wrist_w suit (oracle_040/flags.tsv): `--wrist-sleeve 3 4 1 1 --hand-tuck 0 0 0 0
// --hand-pose-fade 20 45`, i.e. BACK 3 mm, FRONT 4 mm, DEPTH 1 mm, HAND_END on.
inline constexpr int kWristSleeve[4] = {3, 4, 1, 1};

// Per side (band 0x9105 with hand 0x9005, band 0x910B with hand 0x900B): the band object's one converted part gets three
// or more rings of new vertices copied from its forearm-only open edge (back = BACK toward the elbow, the seam, and the
// front rings every <= 3 mm up to FRONT toward the hand, each DEPTH toward the arm axis; the front rings take the band's
// barycentric weights at the closest band point, weights <= 1e-6 dropped, renormalised) and both windings of the
// triangles between them, appended to the part's last mesh; with HAND_END the same at the band's hand-only open edge.
// Numerics: every 3-vector `@` is num::NpDotFused; np.linalg.norm without axis is sqrt(NpDotFused(v, v)); with axis=1
// it is sqrt(NpSumLastAxis(squares)); np.cross is numpy's formula; the weld key is hands::WeldCoord; lstsq is the closed
// form of oracle_040/census/CENSUS.md (Step 3), equal to lstsq on all 8 W suits; sum(w.values()) is a PLAIN left-to-right
// sum from 0.0, not num::PySum: the values are numpy float64 (a float subclass, not an exact float), so CPython's sum
// takes its one-by-one path, not its compensated one (ledger X040-E45; pinned by w2_plain_sum in suitconv_fixes_host_test).
//
// Refusals (core::Fail, stage "w2"; each WB assert / KeyError has its own fixed text, "wrist sleeve: " + one of):
//   "band <code> missing or rigid" (WB:141), "band <code>: expected one converted decl, got <n>" (:143),
//   "band <code>: part with per-vertex extras" (:145), "band <code>: too few forearm-only open edges (<n>)" (:165),
//   "band <code>: expected one forearm bone, got <n>" (:167), "band <code>: ring not on the forearm side" (:172),
//   "band <code>: too few hand-only open edges (<n>)" (:176), "band <code>: hand ring not at the hand" (:177),
//   "band <code>: no mesh ends at the index buffer end" (:187), "band <code>: seam triangles outside the last mesh" (:190),
//   "band <code>: 65535 or more vertices" (:223), "band <code>: sleeve triangles lost in the strip" (:247),
//   "no channel <code>" / "no bind position for object <id>" (KeyError of chan2id / bind4),
//   "band <code>: degenerate triangle at the front ring" (the closed form's den == 0 or a non-finite l1 / l2).
// Differences from the Python, on inputs the 8 W suits do not have: a degenerate closest triangle is refused (Python's
// lstsq would return its minimum-norm answer); every refusal is checked before the part is changed for that end.
// The closed form equals lstsq after the float32 pack (CENSUS.md row 15: whole suits byte-equal), not in every float64
// bit (a weight can differ by 1-2 ulps). Python's report.append text is not ported. `dump` (may be null) receives one line
// per side and per new vertex, "side 0x9105 n0 <n0> new <k>" then "v <index> <bone>:<8 hex digits of the weight's
// float32 bits> ..." in dict order: the text tools/w2_run.py of oracle_040_wref writes for the Python, with each float64
// weight there packed to float32.
void SleeveWrists(std::vector<std::optional<core::Object>>& objects, const core::PyDict<int64_t, int64_t>& chan2id,
                  const core::PyDict<int64_t, core::Vec3>& bind4, const int (&sleeve)[4], std::string* dump = nullptr);

// _closest(q, T) for one triangle (WB:35-64, the loop body): the closest point of triangle (a, b, c) to q, Ericson
// 5.1.5 with numpy's `@` (NpDotFused). Exposed for the w2_dot_fused pin.
core::Vec3 ClosestPoint(const core::Vec3& q, const core::Vec3& a, const core::Vec3& b, const core::Vec3& c);

// The forearm layout the .cat's type-2 map draws, both sides checked: kA when 90 04 and 90 0a are drawn (and no 91 20 /
// 91 21), kB when 91 20 and 91 21 are drawn without 90 04 / 90 0a. nullopt, with *why filled, for a map that draws
// neither on a side, both on a side, or a different layout on each side, and for a .cat whose type-2 map cannot be read.
std::optional<T1Layout> DetectT1Layout(std::span<const uint8_t> cat, std::string* why);

// T1 on one suit's .tpr and .cat (patch()). Returns false, with *why holding the refusal's fixed reason, when a side's
// layout is not `expect` or any step of patch() would fail; tpr and cat are then unchanged. On success *why gets one
// summary line per side.
bool TwistWrists(std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat, T1Layout expect, std::string* why);

// The hook's call: TwistWrists with the suit's expected layout; a refusal throws ConvertError("wrist twist: " + reason).
// ConvertSuit runs it as the LAST step of the kX040 block (stage "t1"): the oracle applies T1 after every other flag
// (oracle_040/REPORT.md:9, "<flags> + T1").
void TwistPass(const SuitFix& fix, std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat);

}  // namespace doa4::suitconv::wrist
