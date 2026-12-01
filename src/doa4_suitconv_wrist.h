// Suit converter (X040): the wrist fixes of the 0.4.0 converter (T1 wrist twist on every suit; the W sleeve, hand tuck
// and hand pose fade where the suit's SuitFix row has wrist_w). Run by ConvertSuit at Level::kX040 only, on the two
// finished files. Pure C++.
//
// T1 (X040 Task 3) is a port of patch() in the frozen oracle snapshot's fixes_w/wrist_twist_w.py (doax2_work/oracle_040/
// scripts_snapshot; the snapshot's tpr.py is the recipe tpr.py this converter's tpr port names). Per side (left: forearm
// 0x04, hand 0x05, upper arm 0x08, new bone 0x20; right: 0x0A, 0x0B, 0x0E, 0x21) the forearm object gets an F2 weights
// element (slot 1 = 0 on the elbow-skin ring, 1 on the band ring, linear in the position along the elbow-to-wrist axis
// between them, clipped to [0, 1]), its vertex buffers are copied with the weights appended to each vertex, and its
// palette becomes [hand, upper arm]. Layout A (forearm drawn 90 04 / 90 0a) rewrites that draw op to 91 20 / 91 21;
// layout B (already drawn 91 20 / 91 21, rigid) leaves the .cat as it is.
//
// Differences from the Python, all on inputs the 34 suits never have: the layout is checked per side against the fix
// table's expectation (Python takes whatever each side holds); every Python assert, KeyError and IndexError is a false
// return with a fixed reason instead of an exception; a read past a buffer is refused where a Python slice would come back
// short; a NaN position along the axis is refused (Python would write NaN weights).

#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include "doa4_suitconv_recipe.h"

namespace doa4::suitconv::wrist {

// The 0.4.0 wrist pass (W sleeve, hand tuck, hand pose fade) over one suit's converted .tpr and .cat. Empty until X040
// Task 4.
void Pass(const SuitFix& fix, std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat);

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
