// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once
#include <cstdint>
#include "doa2u_shader_recipe.h"
struct PPCContext;
namespace doa4::doa2u {
// DOA4 Online: each returns kShaderRefused (doa2u_shader_recipe.h) when its shader cannot be derived from the loaded
// DOA4 image; the caller then keeps the native shader.
uint32_t CreateMaterialPixelShader(PPCContext& context,uint8_t* base,uint32_t kind);
uint32_t CreateShadowVertexShader(PPCContext& context,uint8_t* base);
}
