// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "generated/default/dead_or_alive_4_funcs.h"
#include "rollback/rb_announce.h"
#include "doa2u_guest_material.h"
#include "doa2u_material_shaders.h"
#include "doa2u_shadow_shaders.h"
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>
namespace doa4::doa2u {
namespace {
// DOA4 Online: the shader blobs are derived from the loaded DOA4 image (doa2u_shader_recipe.h), not stored. A recipe
// that does not reproduce its pinned shader (the patch's, or for kinds 3/4 the fix 3 version) is
// refused by name (the creators then return kShaderRefused and the
// runtime keeps the native shader); nothing is thrown and no partial blob reaches the guest.
std::vector<uint8_t> Derive(uint8_t* base,const ShaderRecipe& recipe){
 std::string reason;
 auto blob=DeriveShader(base,uint32_t(REX_IMAGE_BASE),uint32_t(REX_IMAGE_BASE+REX_IMAGE_SIZE),recipe,&reason);
 if(blob.empty())REXLOG_ERROR("[doa4][DOA2U] shader {} refused, native shader kept: {}",recipe.name,reason);
 return blob;
}
}
uint32_t CreateShadowVertexShader(PPCContext& ctx,uint8_t* base){
 const auto blob=Derive(base,ShadowVertexShaderRecipe());if(blob.empty())return kShaderRefused;
 const auto saved=ctx;const auto host=ctx.fpscr.GetCSR();
 struct Restore{PPCContext& ctx;PPCContext saved;uint32_t host;~Restore(){ctx=saved;ctx.fpscr.SetCSR(host);}} restore{ctx,saved,host};
 ctx.r1.u64-=4096;REX_STORE_U32(ctx.r1.u32,saved.r1.u32);auto source=ctx.r1.u32+256;
 DOA4_RB_ANNOUNCE(base+source,blob.size());
 std::memcpy(base+source,blob.data(),blob.size());ctx.r3.u64=source;sub_82751AF0(ctx,base);
 if(!ctx.r3.u32)throw std::runtime_error("source shadow vertex shader allocation failed");return ctx.r3.u32;
}
uint32_t CreateMaterialPixelShader(PPCContext& ctx,uint8_t* base,uint32_t kind){
 const auto* recipe=MaterialShaderRecipe(kind);if(!recipe)throw std::runtime_error("invalid source material shader");
 const auto blob=Derive(base,*recipe);if(blob.empty())return kShaderRefused;
 if(blob.size()>2048)throw std::runtime_error("invalid source material shader");
 const auto saved=ctx;const auto host=ctx.fpscr.GetCSR();
 struct Restore{PPCContext& ctx;PPCContext saved;uint32_t host;~Restore(){ctx=saved;ctx.fpscr.SetCSR(host);}} restore{ctx,saved,host};
 ctx.r1.u64-=4096;REX_STORE_U32(ctx.r1.u32,saved.r1.u32);auto source=ctx.r1.u32+256;
 DOA4_RB_ANNOUNCE(base+source,blob.size());
 std::memcpy(base+source,blob.data(),blob.size());ctx.r3.u64=source;sub_827517E8(ctx,base);
 if(!ctx.r3.u32)throw std::runtime_error("source pixel shader allocation failed");return ctx.r3.u32;
}
}
