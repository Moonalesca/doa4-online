// Suit converter (X040): the chain port of the 0.4.0 converter (--port-chains, --chain-head-on-neck, --head-fit,
// --chain-rest-pull, per the suit's SuitFix row). Run by ConvertSuit at Level::kX040 only, on the two finished files.
// Task 2 lands the module empty: Pass returns without changing anything. Pure C++.

#pragma once

#include <cstdint>
#include <vector>

#include "doa4_suitconv_recipe.h"

namespace doa4::suitconv::chains {

// The 0.4.0 chain pass over one suit's converted .tpr and .cat. Empty until its X040 task.
void Pass(const SuitFix& fix, std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat);

}  // namespace doa4::suitconv::chains
