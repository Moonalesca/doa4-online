// Suit converter (X040): the wrist fixes. See doa4_suitconv_wrist.h.

#include "doa4_suitconv_fp.h"

#include "doa4_suitconv_wrist.h"

namespace doa4::suitconv::wrist {

void Pass(const SuitFix& fix, std::vector<uint8_t>& tpr, std::vector<uint8_t>& cat) {
  (void)fix;
  (void)tpr;
  (void)cat;
}

}  // namespace doa4::suitconv::wrist
