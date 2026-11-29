// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once
#include <cstdint>
#include <vector>
struct PPCContext;
namespace doa4::doa2u {
// Uses the native controller's current matrix. Preserves guest registers,
// floating-point mode and the shared matrix while calling native submission.
std::vector<uint8_t> AccessorySignature(uint8_t* base,uint32_t descriptor,uint32_t kind);
void EmitAccessoryDraw(PPCContext& context,uint8_t* base,uint32_t descriptor,uint32_t kind,uint32_t stage);
}
