// Suit converter (X040): the chain port. See doa4_suitconv_chains.h.

#include "doa4_suitconv_fp.h"

#include "doa4_suitconv_chains.h"

namespace doa4::suitconv::chains {

void Pass(const SuitFix& fix, std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat) {
  (void)fix;
  (void)tpr;
  (void)cat;
}

}  // namespace doa4::suitconv::chains
