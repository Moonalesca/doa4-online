// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once
#include <cstdint>
struct PPCContext;
namespace doa4::doa2u {
// Original 553D0 / 55DC0 recurrences in native controller storage.
void EvaluateSourceEffect(PPCContext&,uint8_t* base,uint32_t descriptor,uint32_t kind);
}
