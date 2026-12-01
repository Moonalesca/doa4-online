// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
// DOA4 Online: the patch's replacement shaders as recipes. No shader bytes of either game are stored here: each
// shader is derived at run time from the player's own DOA4 image (the loaded executable in guest memory). A piece
// either copies `length` bytes of the image at guest `address`, or (address 0) takes the next `length` bytes of
// the recipe's literal bytes, which are the patch authors' own changes. The finished blob must match `sha256` (the
// patch's shader); otherwise the runtime refuses that shader and keeps the native one (doa2u_shader_recipe.h).
// Fix 3 (DOA4 Online, MIT): the kind 3 and kind 4 recipes' literal bytes also hold DOA4 Online's own changed bytes,
// so their `sha256` is that of our changed blob, not the patch's shader (see the comment at those recipes).
// Copies come only from the image's read-only data (below 0x822F0000); the recipes were made once from the patch's
// tables and the DOA4 USA/Europe Rev 1 image (DOA2U phase 2, Task 1 fix round 1).
#pragma once
#include "doa2u_shader_recipe.h"
namespace doa4::doa2u {
inline constexpr uint8_t material_shader_1_literal[6]={
  0x70,0x6c,0x1b,0xa1,0x03,0xff,
};
inline constexpr ShaderPiece material_shader_1_pieces[]={
  {0x8209C528u,474},
  {0,1},
  {0x820A6A27u,11},
  {0x8209C70Eu,76},
  {0,5},
  {0x8209C75Fu,73},
};
inline constexpr ShaderRecipe material_shader_1{"material_shader_1",material_shader_1_pieces,material_shader_1_literal,640,{0xa0,0x5f,0x79,0xb9,0x80,0x6e,0x84,0xa4,0x8c,0xbd,0xb5,0x36,0xf2,0x0c,0x0d,0x39,0x53,0x2c,0x4e,0x09,0x77,0x8b,0x1e,0x5e,0xaf,0xa7,0xd8,0x1e,0x47,0xea,0x50,0xda}};
inline constexpr uint8_t material_shader_2_literal[13]={
  0x70,0x09,0x10,0x10,0x08,0x00,0x03,0x00,0x1b,0x1b,0x00,0xe1,0x03,
};
inline constexpr ShaderPiece material_shader_2_pieces[]={
  {0x8209C528u,11},
  {0x8209C5CBu,4},
  {0x8209C537u,459},
  {0,4},
  {0x8209C706u,103},
  {0,9},
  {0x8209D1D6u,11},
  {0x8209C775u,51},
};
inline constexpr ShaderRecipe material_shader_2{"material_shader_2",material_shader_2_pieces,material_shader_2_literal,652,{0xf1,0x61,0x29,0xe1,0x88,0xf0,0xe3,0x65,0xe7,0x21,0xc9,0x69,0xd6,0x03,0xc3,0xc7,0x47,0xcc,0x69,0x01,0xa2,0xf3,0xfa,0xdd,0xe3,0x63,0x59,0x46,0xa4,0x93,0xe9,0x75}};
// fix 3 (DOA4 Online, MIT): layer weight = layer alpha. Our change to the patch's kind 3 and kind 4 recipes (the
// patch's own bytes for kinds 1 and 2 are unchanged): each layer lerp `mad r4 = rL * weight + r4` weighted its colour
// by r5.w; now its colour lanes are weighted by the alpha its own layer texture fetched into rL.w, and its alpha lane
// keeps r5.w, so the output alpha is computed as before. The scalar halves of the two ALU instructions before each
// lerp (unused before) copy the layer's .w (and r5.w) into the dead register r0 (`maxs r0.c = rL.ww`), and the lerp's
// weight operand reads r0 (kind 3: r0.xxxw; kind 4: r0.xxxw, then r0.yyyw). Same size, every other instruction
// byte-equal; the new literal bytes are ours (fix 3 Task 4 ruling, np_runs/d2u2lk/fix3/t4/RULING.md), the copies
// still come only from the image's read-only data, and the SHA-256 pins are those of the new blobs.
inline constexpr uint8_t material_shader_3_literal[26]={
  0x70,0x0a,0x30,0x11,0x10,0x18,0x14,0x18,0x00,0x04,0x00,0x1b,0x1b,0x1b,0xe1,0x04,0x05,0x01,0x14,0x8f,
  0x1b,0x04,0x05,0x2c,0x00,0x04,
};
inline constexpr ShaderPiece material_shader_3_pieces[]={
  {0x8209C528u,11},
  {0x821753D3u,12},
  {0x8209C53Fu,438},
  {0x821851C5u,13},
  {0,4},
  {0x8209C706u,78},
  {0,2},
  {0x82185226u,10},
  {0,14},
  {0x8205DA06u,5},
  {0,1},
  {0x8205DA0Cu,2},
  {0,2},
  {0x82054BC8u,6},
  {0,1},
  {0x82054BCFu,3},
  {0,2},
  {0x8209C754u,84},
};
inline constexpr ShaderRecipe material_shader_3{"material_shader_3",material_shader_3_pieces,material_shader_3_literal,688,{0xc9,0x68,0xd0,0x2e,0xe8,0x51,0x3b,0x3f,0x06,0xd4,0xf9,0xa9,0xa0,0x1a,0x1c,0x75,0x30,0x82,0xa8,0xe8,0x67,0xc7,0x2d,0x37,0x27,0xad,0x1c,0x14,0xba,0xe6,0x68,0xd4}};
inline constexpr uint8_t material_shader_4_literal[37]={
  0x15,0x30,0x70,0x0b,0x50,0x10,0x18,0x28,0x14,0x18,0x00,0x04,0x00,0x1b,0x1b,0x1b,0xe1,0x04,0x05,0x01,
  0x14,0x8f,0x1b,0x04,0x05,0x2c,0x00,0x04,0x14,0x2f,0x1b,0x04,0x02,0x31,0x02,0x00,0x04,
};
inline constexpr ShaderPiece material_shader_4_pieces[]={
  {0x8209C528u,10},
  {0x821D47C2u,13},
  {0x8209C53Fu,438},
  {0,2},
  {0x8209C6F7u,11},
  {0,3},
  {0x821666F5u,9},
  {0x8209C70Eu,70},
  {0,2},
  {0x821C91E6u,11},
  {0,1},
  {0x82166F0Eu,10},
  {0,14},
  {0x8205DA06u,5},
  {0,1},
  {0x8205DA0Cu,2},
  {0,2},
  {0x82054BC8u,6},
  {0,1},
  {0x82054BCFu,3},
  {0,4},
  {0x8205741Au,5},
  {0,1},
  {0x82057420u,2},
  {0,2},
  {0x82054BC8u,6},
  {0,1},
  {0x82054BCFu,2},
  {0,3},
  {0x8209C754u,84},
};
inline constexpr ShaderRecipe material_shader_4{"material_shader_4",material_shader_4_pieces,material_shader_4_literal,724,{0x7e,0x93,0xb3,0x13,0x90,0x01,0xc2,0xf3,0xbe,0xc4,0x3c,0x8d,0x1f,0xa4,0x86,0xf3,0x8d,0x36,0x96,0xc2,0x7c,0x83,0xcb,0xc1,0xd2,0x85,0x6a,0x90,0xfe,0x6c,0xf4,0xab}};
inline const ShaderRecipe* MaterialShaderRecipe(unsigned kind){switch(kind){
case 1:return &material_shader_1;
case 2:return &material_shader_2;
case 3:return &material_shader_3;
case 4:return &material_shader_4;
default:return nullptr;}}
}  // namespace doa4::doa2u
