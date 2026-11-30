// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
// DOA4 Online: the patch's replacement shaders as recipes. No shader bytes of either game are stored here: each
// shader is derived at run time from the player's own DOA4 image (the loaded executable in guest memory). A piece
// either copies `length` bytes of the image at guest `address`, or (address 0) takes the next `length` bytes of
// the recipe's literal bytes, which are the patch authors' own changes. The finished blob must match `sha256` (the
// patch's shader); otherwise the runtime refuses that shader and keeps the native one (doa2u_shader_recipe.h).
// Copies come only from the image's read-only data (below 0x822F0000); the recipes were made once from the patch's
// tables and the DOA4 USA/Europe Rev 1 image (DOA2U phase 2, Task 1 fix round 1).
#pragma once
#include "doa2u_shader_recipe.h"
namespace doa4::doa2u {
inline constexpr uint8_t shadow_vertex_0_literal[23]={
  0xb0,0x0c,0x0c,0x70,0x40,0x15,0x39,0x2e,0x03,0x0c,0x0f,0x0d,0xc6,0x8f,0x0d,0xab,0x01,0x0e,0x49,0x49,0xc8,0x03,0xc0,
};
inline constexpr ShaderPiece shadow_vertex_0_pieces[]={
  {0x82160BE0u,7},
  {0,1},
  {0x82160BE8u,55},
  {0,1},
  {0x82160C20u,28},
  {0x821CE9CAu,4},
  {0x8217028Eu,11},
  {0x82160C09u,4},
  {0x821CE9EBu,15},
  {0,1},
  {0x82160C5Fu,8},
  {0x8218CEABu,15},
  {0x82160C76u,4},
  {0,1},
  {0x82160C7Bu,5},
  {0x82160C2Au,5},
  {0x82160C00u,11},
  {0x821CEA18u,14},
  {0,1},
  {0x821CEA27u,12},
  {0x82160C9Bu,9},
  {0,1},
  {0x821CEA3Du,4},
  {0,2},
  {0x82160CABu,4},
  {0,1},
  {0x821CEA48u,10},
  {0,2},
  {0x821CEA54u,10},
  {0,1},
  {0x821CEA47u,6},
  {0,6},
  {0x821CEA5Fu,6},
  {0,2},
  {0x82160C87u,5},
  {0,3},
  {0x8215EEA3u,9},
};
inline constexpr ShaderRecipe shadow_vertex_0{"shadow_vertex_0",shadow_vertex_0_pieces,shadow_vertex_0_literal,284,{0xa1,0xa4,0x8e,0x4a,0xc4,0xab,0x9a,0xba,0x32,0xa0,0xfc,0xe3,0xaf,0xac,0x7b,0x96,0x02,0xd7,0x45,0x80,0x8c,0xe6,0xf7,0xc5,0xbf,0xcf,0xc8,0x36,0xa4,0x0b,0xfc,0x1f}};
inline const ShaderRecipe& ShadowVertexShaderRecipe(){return shadow_vertex_0;}
}  // namespace doa4::doa2u
