// Suit converter (X040): the wrist fixes of the 0.4.0 converter (T1 wrist twist on every suit; the W sleeve, hand tuck
// and hand pose fade where the suit's SuitFix row has wrist_w). Run by ConvertSuit at Level::kX040 only, on the two
// finished files. Task 2 lands the module empty: Pass returns without changing anything. Pure C++.

#pragma once

#include <cstdint>
#include <vector>

#include "doa4_suitconv_recipe.h"

namespace doa4::suitconv::wrist {

// The 0.4.0 wrist pass over one suit's converted .tpr and .cat. Empty until X040 Task 3.
void Pass(const SuitFix& fix, std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat);

}  // namespace doa4::suitconv::wrist
