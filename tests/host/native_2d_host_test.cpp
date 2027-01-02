// Host test for src/render/doa4_native_2d.h (pure 2D vertex unpacking, blend/swizzle/sampler decoders, frame command PODs).
// Built and run by run_native_2d_test.bat (pure game-only, POSIX-compatible).

#include "render/doa4_native_2d.h"

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <utility>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using doa4::native_render::Classify2DShader;
using doa4::native_render::ClearCmd;
using doa4::native_render::CoalesceTextureUploads;
using doa4::native_render::ComputeScaledAliasDims;
using doa4::native_render::ComputeScaledResolveDestRect;
using doa4::native_render::DecodeBlendState;
using doa4::native_render::DecodeSamplerKey;
using doa4::native_render::DecodeSwizzleChannel;
using doa4::native_render::DecodeXbox360GammaRampToRgba16Unorm;
using doa4::native_render::Draw2DCmd;
using doa4::native_render::FillIdentityXboxGammaLutRgba16;
using doa4::native_render::kDevActiveVertexShaderOffset;
using doa4::native_render::kDevBlendAndPresentFlagsOffset;
using doa4::native_render::kDevDepthStencilOffset;
using doa4::native_render::kDevPaSuScModeCntlOffset;
using doa4::native_render::kDevPixelShaderOffset;
using doa4::native_render::kDevRbAlphaRefOffset;
using doa4::native_render::kDevRbBlendControl0Offset;
using doa4::native_render::kDevRbBlendRedOffset;
using doa4::native_render::kDevRbColorControlOffset;
using doa4::native_render::kDevRbColorMaskOffset;
using doa4::native_render::kDevRenderTargetsOffset;
using doa4::native_render::kDevScissorRectOffset;
using doa4::native_render::kDevScissorTestEnableOffset;
using doa4::native_render::kDevTextureFetchOffset;
using doa4::native_render::kDevTexturesOffset;
using doa4::native_render::kDevViewportOffset;
using doa4::native_render::kDevVsConstantsOffset;
using doa4::native_render::kFrameTargetColorSurfaceOffset;
using doa4::native_render::kFrameTargetDepthSurfaceOffset;
using doa4::native_render::kGlobalBlitPs8Bit;
using doa4::native_render::kGlobalBlitPs8BitPreset2;
using doa4::native_render::kGlobalBlitPs8BitScreen;
using doa4::native_render::kGlobalBlitPsPaletted;
using doa4::native_render::kGlobalBlitPsTextured;
using doa4::native_render::kGlobalBlitPsUntextured;
using doa4::native_render::kGlobalBlitVsUv0;
using doa4::native_render::kGlobalBlitVsUv1;
using doa4::native_render::kGlobalBlitVsUv2;
using doa4::native_render::kGlobalDefaultTargetsPtr;
using doa4::native_render::kGlobalYuvHandles;
using doa4::native_render::Known2DShaders;
using doa4::native_render::kPrimQuadList;
using doa4::native_render::kPrimRectList;
using doa4::native_render::kPrimTriangleList;
using doa4::native_render::kPrimTriangleStrip;
using doa4::native_render::kTexBaseFlushOffset;
using doa4::native_render::kTexFetchOffset;
using doa4::native_render::kTexFetchSizeOffset;
using doa4::native_render::kXboxGammaRampBytes;
using doa4::native_render::Native2DVertex;
using doa4::native_render::NativeBlendKey;
using doa4::native_render::NativeCmdEntry;
using doa4::native_render::NativeCmdType;
using doa4::native_render::NativeFrameCommands;
using doa4::native_render::NativePostEffect;
using doa4::native_render::NativeSamplerKey;
using doa4::native_render::NativeShaderKind;
using doa4::native_render::NativeTextureFormat;
using doa4::native_render::PackRgba8ToRgbx8;
using doa4::native_render::ParseSwapPostEffect;
using doa4::native_render::ResolveCmd;
using doa4::native_render::ScaledRect;
using doa4::native_render::SetRenderTargetCmd;
using doa4::native_render::TextureUploadCmd;
using doa4::native_render::UnpackImmediateVertices;

// Compile-time constexpr checks.
static_assert(sizeof(Native2DVertex) == 44);
static_assert(kDevTextureFetchOffset == 0x0480u);
static_assert(kDevVsConstantsOffset == 0x0780u);
static_assert(kDevBlendAndPresentFlagsOffset == 0x2CBCu);
static_assert(kDevRbColorMaskOffset == 0x2D1Cu);
static_assert(kDevRbBlendRedOffset == 0x2D20u);
static_assert(kDevRbAlphaRefOffset == 0x2D44u);
static_assert(kDevRbBlendControl0Offset == 0x2D78u);
static_assert(kDevRbColorControlOffset == 0x2D7Cu);
static_assert(kDevPaSuScModeCntlOffset == 0x2D88u);
static_assert(kDevScissorTestEnableOffset == 0x2EB0u);
static_assert(kDevRenderTargetsOffset == 0x30F8u);
static_assert(kDevDepthStencilOffset == 0x3108u);
static_assert(kDevTexturesOffset == 0x31A0u);
static_assert(kDevViewportOffset == 0x3208u);
static_assert(kDevScissorRectOffset == 0x3220u);
static_assert(kDevPixelShaderOffset == 0x3290u);
static_assert(kDevActiveVertexShaderOffset == 0x3294u);
static_assert(kTexBaseFlushOffset == 0x08u);
static_assert(kTexFetchOffset == 0x10u);
static_assert(kTexFetchSizeOffset == 0x18u);
static_assert(kGlobalYuvHandles == 0x831A5FD8u);
static_assert(kGlobalBlitPsPaletted == 0x8319FC00u);
static_assert(kGlobalBlitPs8BitScreen == 0x8319FC04u);
static_assert(kGlobalBlitPs8BitPreset2 == 0x8319FC08u);
static_assert(kGlobalBlitPs8Bit == 0x8319FC0Cu);
static_assert(kGlobalBlitPsUntextured == 0x8319FC10u);
static_assert(kGlobalBlitPsTextured == 0x8319F4CCu);
static_assert(kGlobalBlitVsUv2 == 0x8319FC44u);
static_assert(kGlobalBlitVsUv1 == 0x8319FC48u);
static_assert(kGlobalBlitVsUv0 == 0x8319FC4Cu);
static_assert(kGlobalDefaultTargetsPtr == 0x8357A144u);
static_assert(kFrameTargetColorSurfaceOffset == 0x100u);
static_assert(kFrameTargetDepthSurfaceOffset == 0x118u);
static_assert(kPrimTriangleList == 0x04u);
static_assert(kPrimTriangleStrip == 0x06u);
static_assert(kPrimRectList == 0x08u);
static_assert(kPrimQuadList == 0x0Du);
static_assert(DecodeSwizzleChannel(0xFFFFFFFFu, 4u) <= 5u);
static_assert(ParseSwapPostEffect("none") == NativePostEffect::kNone);
static_assert(ParseSwapPostEffect("") == NativePostEffect::kNone);
static_assert(ParseSwapPostEffect("fxaa") == NativePostEffect::kFxaa);
static_assert(ParseSwapPostEffect("fxaa_extreme") == NativePostEffect::kFxaaExtreme);
static_assert(ParseSwapPostEffect("unknown") == NativePostEffect::kNone);

constexpr bool CheckScaledDimsConstexpr() noexcept {
  uint32_t w = 0u;
  uint32_t h = 0u;
  ComputeScaledAliasDims(1280u, 720u, 2560u, 1440u, w, h);
  if (w != 2560u || h != 1440u) {
    return false;
  }
  ComputeScaledAliasDims(64u, 64u, 2560u, 1440u, w, h);
  return w == 64u && h == 64u;
}
static_assert(CheckScaledDimsConstexpr());
static_assert(ComputeScaledResolveDestRect(1280u, 720u, 2560u, 1440u, false, nullptr, false,
                                           nullptr) == ScaledRect{0, 0, 2560, 1440});

constexpr bool ApproxEq(float a, float b, float eps = 1e-5f) noexcept {
  const float d = a - b;
  return d >= -eps && d <= eps;
}

void AppendBeU32(std::vector<uint8_t>& buf, uint32_t v) {
  buf.push_back(static_cast<uint8_t>((v >> 24u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>((v >> 16u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>(v & 0xFFu));
}

void AppendBeF32(std::vector<uint8_t>& buf, float f) {
  AppendBeU32(buf, std::bit_cast<uint32_t>(f));
}

void AppendVert16(std::vector<uint8_t>& buf, float x, float y, float z, uint32_t argb) {
  AppendBeF32(buf, x);
  AppendBeF32(buf, y);
  AppendBeF32(buf, z);
  AppendBeU32(buf, argb);
}

void AppendVert20(std::vector<uint8_t>& buf, float x, float y, float z, float u, float v) {
  AppendBeF32(buf, x);
  AppendBeF32(buf, y);
  AppendBeF32(buf, z);
  AppendBeF32(buf, u);
  AppendBeF32(buf, v);
}

void AppendVert24(std::vector<uint8_t>& buf,
                  float x,
                  float y,
                  float z,
                  uint32_t argb,
                  float u,
                  float v) {
  AppendBeF32(buf, x);
  AppendBeF32(buf, y);
  AppendBeF32(buf, z);
  AppendBeU32(buf, argb);
  AppendBeF32(buf, u);
  AppendBeF32(buf, v);
}

void AppendVert32(std::vector<uint8_t>& buf,
                  float x,
                  float y,
                  float z,
                  uint32_t argb,
                  float u0,
                  float v0,
                  float u1,
                  float v1) {
  AppendBeF32(buf, x);
  AppendBeF32(buf, y);
  AppendBeF32(buf, z);
  AppendBeU32(buf, argb);
  AppendBeF32(buf, u0);
  AppendBeF32(buf, v0);
  AppendBeF32(buf, u1);
  AppendBeF32(buf, v1);
}

constexpr uint32_t PackSwizzleDword3(uint32_t x, uint32_t y, uint32_t z, uint32_t w) noexcept {
  return ((x & 7u) << 1u) | ((y & 7u) << 4u) | ((z & 7u) << 7u) | ((w & 7u) << 10u);
}

void TestOffsets() {
  CHECK(sizeof(Native2DVertex) == 44u);
  CHECK(kDevTextureFetchOffset == 0x0480u);
  CHECK(kDevVsConstantsOffset == 0x0780u);
  CHECK(kDevBlendAndPresentFlagsOffset == 0x2CBCu);
  CHECK(kDevRbColorMaskOffset == 0x2D1Cu);
  CHECK(kDevRbBlendRedOffset == 0x2D20u);
  CHECK(kDevRbAlphaRefOffset == 0x2D44u);
  CHECK(kDevRbBlendControl0Offset == 0x2D78u);
  CHECK(kDevRbColorControlOffset == 0x2D7Cu);
  CHECK(kDevPaSuScModeCntlOffset == 0x2D88u);
  CHECK(kDevScissorTestEnableOffset == 0x2EB0u);
  CHECK(kDevRenderTargetsOffset == 0x30F8u);
  CHECK(kDevDepthStencilOffset == 0x3108u);
  CHECK(kDevTexturesOffset == 0x31A0u);
  CHECK(kDevViewportOffset == 0x3208u);
  CHECK(kDevScissorRectOffset == 0x3220u);
  CHECK(kDevPixelShaderOffset == 0x3290u);
  CHECK(kDevActiveVertexShaderOffset == 0x3294u);
  CHECK(kTexBaseFlushOffset == 0x08u);
  CHECK(kTexFetchOffset == 0x10u);
  CHECK(kTexFetchSizeOffset == 0x18u);
  CHECK(kGlobalYuvHandles == 0x831A5FD8u);
  CHECK(kGlobalBlitPsPaletted == 0x8319FC00u);
  CHECK(kGlobalBlitPs8BitScreen == 0x8319FC04u);
  CHECK(kGlobalBlitPs8BitPreset2 == 0x8319FC08u);
  CHECK(kGlobalBlitPs8Bit == 0x8319FC0Cu);
  CHECK(kGlobalBlitPsUntextured == 0x8319FC10u);
  CHECK(kGlobalBlitPsTextured == 0x8319F4CCu);
  CHECK(kGlobalBlitVsUv2 == 0x8319FC44u);
  CHECK(kGlobalBlitVsUv1 == 0x8319FC48u);
  CHECK(kGlobalBlitVsUv0 == 0x8319FC4Cu);
  CHECK(kGlobalDefaultTargetsPtr == 0x8357A144u);
  CHECK(kFrameTargetColorSurfaceOffset == 0x100u);
  CHECK(kFrameTargetDepthSurfaceOffset == 0x118u);
  CHECK(kPrimTriangleList == 0x04u);
  CHECK(kPrimTriangleStrip == 0x06u);
  CHECK(kPrimRectList == 0x08u);
  CHECK(kPrimQuadList == 0x0Du);

  const ResolveCmd default_res{};
  CHECK(default_res.dest_tex_addr == 0u);
  CHECK(default_res.dest_w == 0u);
  CHECK(default_res.dest_h == 0u);
  CHECK(default_res.src_rt_w == 1280u);
  CHECK(default_res.src_rt_h == 720u);
  CHECK(!default_res.has_src_rect);
  CHECK(!default_res.has_dest_point);
  CHECK(default_res.dest_point[0] == 0 && default_res.dest_point[1] == 0);

  NativeFrameCommands frame;
  CHECK(frame.Empty());
  frame.order.push_back(NativeCmdEntry{NativeCmdType::kClear, 0u});
  frame.clears.push_back(ClearCmd{});
  frame.set_rts.push_back(SetRenderTargetCmd{});
  frame.resolves.push_back(ResolveCmd{});
  frame.draws.push_back(Draw2DCmd{});
  frame.vertices.push_back(Native2DVertex{});
  CHECK(!frame.Empty());
  frame.Clear();
  CHECK(frame.Empty());
  CHECK(frame.vertices.empty());
  CHECK(frame.clears.empty());
  CHECK(frame.set_rts.empty());
  CHECK(frame.resolves.empty());
  CHECK(frame.draws.empty());
}

void TestClassify2DShader() {
  Known2DShaders known;
  known.yuv_vs = 0x1001u;
  known.yuv_ps1 = 0x1002u;
  known.yuv_ps2 = 0x1003u;
  known.blit_vs_uv0 = 0x2001u;
  known.blit_vs_uv1 = 0x2002u;
  known.blit_vs_uv2 = 0x2003u;
  known.blit_ps_untextured = 0x3001u;
  known.blit_ps_textured = 0x3002u;
  known.blit_ps_8bit = 0x3003u;
  known.blit_ps_8bit_preset2 = 0x3004u;
  known.blit_ps_8bit_screen = 0x3005u;
  known.blit_ps_paletted = 0x3006u;

  CHECK(Classify2DShader(0u, known) == NativeShaderKind::kUnknown);
  CHECK(Classify2DShader(0xDEADBEEFu, known) == NativeShaderKind::kUnknown);
  CHECK(Classify2DShader(known.yuv_vs, known) == NativeShaderKind::kUnknown);
  CHECK(Classify2DShader(known.blit_vs_uv0, known) == NativeShaderKind::kUnknown);
  CHECK(Classify2DShader(known.blit_vs_uv1, known) == NativeShaderKind::kUnknown);
  CHECK(Classify2DShader(known.blit_vs_uv2, known) == NativeShaderKind::kUnknown);
  CHECK(Classify2DShader(known.yuv_ps1, known) == NativeShaderKind::kYuvVideo);
  CHECK(Classify2DShader(known.yuv_ps2, known) == NativeShaderKind::kYuvVideo);
  CHECK(Classify2DShader(known.blit_ps_untextured, known) == NativeShaderKind::kBlitUntextured);
  CHECK(Classify2DShader(known.blit_ps_textured, known) == NativeShaderKind::kBlitTextured);
  CHECK(Classify2DShader(known.blit_ps_8bit, known) == NativeShaderKind::kBlit8Bit);
  CHECK(Classify2DShader(known.blit_ps_8bit_preset2, known) == NativeShaderKind::kBlit8Bit);
  CHECK(Classify2DShader(known.blit_ps_8bit_screen, known) == NativeShaderKind::kBlit8BitScreen);
  CHECK(Classify2DShader(known.blit_ps_paletted, known) == NativeShaderKind::kBlitPaletted);

  // Zero ps_handle must still return kUnknown even when Known2DShaders is default-initialized.
  Known2DShaders empty_known{};
  CHECK(Classify2DShader(0u, empty_known) == NativeShaderKind::kUnknown);
}

void TestUnpackImmediateVertices() {
  // 1. 16B untextured QUADLIST: 4 BE verts -> 6 TRIANGLELIST verts [0,1,2,0,2,3], ARGB 0x80FF4000.
  {
    std::vector<uint8_t> be;
    AppendVert16(be, 10.0f, 20.0f, 0.5f, 0x80FF4000u);
    AppendVert16(be, 110.0f, 20.0f, 0.5f, 0x80FF4000u);
    AppendVert16(be, 110.0f, 70.0f, 0.5f, 0x80FF4000u);
    AppendVert16(be, 10.0f, 70.0f, 0.5f, 0x80FF4000u);

    std::vector<Native2DVertex> out;
    const size_t emitted =
        UnpackImmediateVertices(kPrimQuadList, 4u, 16u, be.data(), be.size(), false, out);
    CHECK(emitted == 6u);
    CHECK(out.size() == 6u);
    // [0, 1, 2, 0, 2, 3]
    CHECK(ApproxEq(out[0].pos[0], 10.0f) && ApproxEq(out[0].pos[1], 20.0f));
    CHECK(ApproxEq(out[1].pos[0], 110.0f) && ApproxEq(out[1].pos[1], 20.0f));
    CHECK(ApproxEq(out[2].pos[0], 110.0f) && ApproxEq(out[2].pos[1], 70.0f));
    CHECK(ApproxEq(out[3].pos[0], 10.0f) && ApproxEq(out[3].pos[1], 20.0f));
    CHECK(ApproxEq(out[4].pos[0], 110.0f) && ApproxEq(out[4].pos[1], 70.0f));
    CHECK(ApproxEq(out[5].pos[0], 10.0f) && ApproxEq(out[5].pos[1], 70.0f));
    CHECK(ApproxEq(out[0].pos[2], 0.5f));
    CHECK(ApproxEq(out[0].color[0], 1.0f));
    CHECK(ApproxEq(out[0].color[1], 64.0f / 255.0f));
    CHECK(ApproxEq(out[0].color[2], 0.0f));
    CHECK(ApproxEq(out[0].color[3], 128.0f / 255.0f));
    CHECK(ApproxEq(out[0].uv0[0], 0.0f) && ApproxEq(out[0].uv0[1], 0.0f));
    CHECK(ApproxEq(out[0].uv1[0], 0.0f) && ApproxEq(out[0].uv1[1], 0.0f));
  }

  // 2. 24B 1-UV QUADLIST with 2 quads where quad 1 is an all-zero D3dSpriteBatch pad quad.
  {
    std::vector<uint8_t> be;
    AppendVert24(be, 0.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f);
    AppendVert24(be, 64.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f);
    AppendVert24(be, 64.0f, 64.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f);
    AppendVert24(be, 0.0f, 64.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f);
    be.resize(be.size() + 4u * 24u, 0u);  // all-zero pad quad

    std::vector<Native2DVertex> out;
    const size_t emitted =
        UnpackImmediateVertices(kPrimQuadList, 8u, 24u, be.data(), be.size(), false, out);
    CHECK(emitted == 6u);
    CHECK(out.size() == 6u);
    CHECK(ApproxEq(out[2].uv0[0], 1.0f) && ApproxEq(out[2].uv0[1], 1.0f));
    CHECK(ApproxEq(out[5].uv0[0], 0.0f) && ApproxEq(out[5].uv0[1], 1.0f));
  }

  // 3. 32B 2-UV QUADLIST preserves both uv0 and uv1.
  {
    std::vector<uint8_t> be;
    AppendVert32(be, 1.0f, 2.0f, 0.25f, 0xFF112233u, 0.1f, 0.2f, 0.3f, 0.4f);
    AppendVert32(be, 2.0f, 2.0f, 0.25f, 0xFF112233u, 0.5f, 0.2f, 0.7f, 0.4f);
    AppendVert32(be, 2.0f, 3.0f, 0.25f, 0xFF112233u, 0.5f, 0.6f, 0.7f, 0.8f);
    AppendVert32(be, 1.0f, 3.0f, 0.25f, 0xFF112233u, 0.1f, 0.6f, 0.3f, 0.8f);

    std::vector<Native2DVertex> out;
    const size_t emitted =
        UnpackImmediateVertices(kPrimQuadList, 4u, 32u, be.data(), be.size(), false, out);
    CHECK(emitted == 6u);
    CHECK(out.size() == 6u);
    CHECK(ApproxEq(out[0].uv0[0], 0.1f) && ApproxEq(out[0].uv0[1], 0.2f));
    CHECK(ApproxEq(out[0].uv1[0], 0.3f) && ApproxEq(out[0].uv1[1], 0.4f));
    CHECK(ApproxEq(out[4].uv0[0], 0.5f) && ApproxEq(out[4].uv0[1], 0.6f));
    CHECK(ApproxEq(out[4].uv1[0], 0.7f) && ApproxEq(out[4].uv1[1], 0.8f));
  }

  // 4. 20B YUV NDC QUADLIST (is_yuv_ndc = true) unpacks pos + uv0 and sets color = {1,1,1,1}.
  {
    std::vector<uint8_t> be;
    AppendVert20(be, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    AppendVert20(be, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    AppendVert20(be, 1.0f, -1.0f, 0.0f, 1.0f, 1.0f);
    AppendVert20(be, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f);

    std::vector<Native2DVertex> out;
    const size_t emitted =
        UnpackImmediateVertices(kPrimQuadList, 4u, 20u, be.data(), be.size(), true, out);
    CHECK(emitted == 6u);
    CHECK(out.size() == 6u);
    CHECK(ApproxEq(out[0].pos[0], -1.0f) && ApproxEq(out[0].pos[1], 1.0f));
    CHECK(ApproxEq(out[2].pos[0], 1.0f) && ApproxEq(out[2].pos[1], -1.0f));
    CHECK(ApproxEq(out[2].uv0[0], 1.0f) && ApproxEq(out[2].uv0[1], 1.0f));
    for (int c = 0; c < 4; ++c) {
      CHECK(ApproxEq(out[0].color[c], 1.0f));
      CHECK(ApproxEq(out[5].color[c], 1.0f));
    }
  }

  // 5. 24B TRIANGLESTRIP (4 verts -> 6 verts [0,1,2,2,1,3]).
  {
    std::vector<uint8_t> be;
    AppendVert24(be, 0.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f);
    AppendVert24(be, 10.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f);
    AppendVert24(be, 0.0f, 10.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f);
    AppendVert24(be, 10.0f, 10.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f);

    std::vector<Native2DVertex> out;
    const size_t emitted =
        UnpackImmediateVertices(kPrimTriangleStrip, 4u, 24u, be.data(), be.size(), false, out);
    CHECK(emitted == 6u);
    CHECK(out.size() == 6u);
    // [0, 1, 2, 2, 1, 3]
    CHECK(ApproxEq(out[0].pos[0], 0.0f) && ApproxEq(out[0].pos[1], 0.0f));
    CHECK(ApproxEq(out[1].pos[0], 10.0f) && ApproxEq(out[1].pos[1], 0.0f));
    CHECK(ApproxEq(out[2].pos[0], 0.0f) && ApproxEq(out[2].pos[1], 10.0f));
    CHECK(ApproxEq(out[3].pos[0], 0.0f) && ApproxEq(out[3].pos[1], 10.0f));
    CHECK(ApproxEq(out[4].pos[0], 10.0f) && ApproxEq(out[4].pos[1], 0.0f));
    CHECK(ApproxEq(out[5].pos[0], 10.0f) && ApproxEq(out[5].pos[1], 10.0f));
  }

  // 6. 24B RECTLIST (3 verts [v0, v1, v2] -> infers v3 = v1 + v2 - v0, emits [v0, v1, v2, v1, v3, v2]).
  {
    std::vector<uint8_t> be;
    AppendVert24(be, 10.0f, 20.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f);
    AppendVert24(be, 50.0f, 20.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f);
    AppendVert24(be, 10.0f, 80.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f);

    std::vector<Native2DVertex> out;
    const size_t emitted =
        UnpackImmediateVertices(kPrimRectList, 3u, 24u, be.data(), be.size(), false, out);
    CHECK(emitted == 6u);
    CHECK(out.size() == 6u);
    // [v0, v1, v2, v1, v3, v2]
    CHECK(ApproxEq(out[0].pos[0], 10.0f) && ApproxEq(out[0].pos[1], 20.0f));
    CHECK(ApproxEq(out[1].pos[0], 50.0f) && ApproxEq(out[1].pos[1], 20.0f));
    CHECK(ApproxEq(out[2].pos[0], 10.0f) && ApproxEq(out[2].pos[1], 80.0f));
    CHECK(ApproxEq(out[3].pos[0], 50.0f) && ApproxEq(out[3].pos[1], 20.0f));
    CHECK(ApproxEq(out[4].pos[0], 50.0f) && ApproxEq(out[4].pos[1], 80.0f));
    CHECK(ApproxEq(out[4].uv0[0], 1.0f) && ApproxEq(out[4].uv0[1], 1.0f));
    CHECK(ApproxEq(out[5].pos[0], 10.0f) && ApproxEq(out[5].pos[1], 80.0f));
  }

  // 7. 24B TRIANGLELIST (3 verts -> 3 verts).
  {
    std::vector<uint8_t> be;
    AppendVert24(be, 1.0f, 2.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f);
    AppendVert24(be, 3.0f, 2.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f);
    AppendVert24(be, 2.0f, 5.0f, 0.0f, 0xFFFFFFFFu, 0.5f, 1.0f);

    std::vector<Native2DVertex> out;
    const size_t emitted =
        UnpackImmediateVertices(kPrimTriangleList, 3u, 24u, be.data(), be.size(), false, out);
    CHECK(emitted == 3u);
    CHECK(out.size() == 3u);
    CHECK(ApproxEq(out[2].pos[0], 2.0f) && ApproxEq(out[2].pos[1], 5.0f));
    CHECK(ApproxEq(out[2].uv0[0], 0.5f) && ApproxEq(out[2].uv0[1], 1.0f));
  }

  // 8. Invalid/truncated inputs return 0 cleanly without mutating `out`.
  {
    std::vector<uint8_t> be(48u, 0x11u);
    std::vector<Native2DVertex> out(1u);
    CHECK(UnpackImmediateVertices(kPrimQuadList, 4u, 24u, be.data(), be.size(), false, out) == 0u);
    CHECK(UnpackImmediateVertices(kPrimQuadList, 4u, 24u, nullptr, 96u, false, out) == 0u);
    CHECK(UnpackImmediateVertices(kPrimQuadList, 4u, 12u, be.data(), be.size(), false, out) == 0u);
    CHECK(UnpackImmediateVertices(kPrimQuadList, 0u, 24u, be.data(), be.size(), false, out) == 0u);
    CHECK(UnpackImmediateVertices(0x7Fu, 3u, 16u, be.data(), be.size(), false, out) == 0u);
    CHECK(UnpackImmediateVertices(kPrimQuadList, 0x40000000u, 16u, be.data(), be.size(), false, out) ==
          0u);
    CHECK(out.size() == 1u);
  }
}

void TestDecodeBlendState() {
  // Disabled (bit 31 == 0): ignore blend control, preserve rb_color_mask low nibble.
  {
    const NativeBlendKey k = DecodeBlendState(0x40000000u, 0x06000706u, 0xFFFFFFF5u);
    CHECK(!k.enable_blend);
    CHECK(k.color_src == 1u);
    CHECK(k.color_dst == 0u);
    CHECK(k.color_op == 0u);
    CHECK(k.alpha_src == 1u);
    CHECK(k.alpha_dst == 0u);
    CHECK(k.alpha_op == 0u);
    CHECK(k.write_mask == 0x05u);
  }

  // Enabled without separate alpha (bit 31 == 1, bit 30 == 0): alpha copies color.
  {
    // color_src = 6 (SrcAlpha), color_op = 4 (RevSubtract), color_dst = 7 (OneMinusSrcAlpha)
    // alpha_src = 1, alpha_op = 0, alpha_dst = 0 (must be ignored and replaced by color).
    const uint32_t rb_blendcontrol0 =
        (6u << 0u) | (4u << 5u) | (7u << 8u) | (1u << 16u) | (2u << 21u) | (3u << 24u);
    const NativeBlendKey k = DecodeBlendState(0x80000000u, rb_blendcontrol0, 0x0000000Fu);
    CHECK(k.enable_blend);
    CHECK(k.color_src == 6u);
    CHECK(k.color_op == 4u);
    CHECK(k.color_dst == 7u);
    CHECK(k.alpha_src == 6u);
    CHECK(k.alpha_op == 4u);
    CHECK(k.alpha_dst == 7u);
    CHECK(k.write_mask == 0x0Fu);
  }

  // Enabled with separate alpha (bit 31 == 1, bit 30 == 1): keeps independent alpha fields.
  {
    // color: src=6, op=0, dst=7; alpha: src=1, op=1, dst=7.
    const uint32_t rb_blendcontrol0 =
        (6u << 0u) | (0u << 5u) | (7u << 8u) | (1u << 16u) | (1u << 21u) | (7u << 24u);
    const NativeBlendKey k = DecodeBlendState(0xC0000000u, rb_blendcontrol0, 0x00000007u);
    CHECK(k.enable_blend);
    CHECK(k.color_src == 6u);
    CHECK(k.color_op == 0u);
    CHECK(k.color_dst == 7u);
    CHECK(k.alpha_src == 1u);
    CHECK(k.alpha_op == 1u);
    CHECK(k.alpha_dst == 7u);
    CHECK(k.write_mask == 0x07u);
  }
}

void TestDecodeSwizzle() {
  // Identity (R, G, B, A) = (0, 1, 2, 3)
  const uint32_t id = PackSwizzleDword3(0u, 1u, 2u, 3u);
  CHECK(DecodeSwizzleChannel(id, 0u) == 0u);
  CHECK(DecodeSwizzleChannel(id, 1u) == 1u);
  CHECK(DecodeSwizzleChannel(id, 2u) == 2u);
  CHECK(DecodeSwizzleChannel(id, 3u) == 3u);

  // A8 (0, 0, 0, R) = (4, 4, 4, 0)
  const uint32_t a8 = PackSwizzleDword3(4u, 4u, 4u, 0u);
  CHECK(DecodeSwizzleChannel(a8, 0u) == 4u);
  CHECK(DecodeSwizzleChannel(a8, 1u) == 4u);
  CHECK(DecodeSwizzleChannel(a8, 2u) == 4u);
  CHECK(DecodeSwizzleChannel(a8, 3u) == 0u);

  // L8 (R, R, R, 1) = (0, 0, 0, 5)
  const uint32_t l8 = PackSwizzleDword3(0u, 0u, 0u, 5u);
  CHECK(DecodeSwizzleChannel(l8, 0u) == 0u);
  CHECK(DecodeSwizzleChannel(l8, 1u) == 0u);
  CHECK(DecodeSwizzleChannel(l8, 2u) == 0u);
  CHECK(DecodeSwizzleChannel(l8, 3u) == 5u);

  // X8R8G8B8 (B, G, R, 1) = (2, 1, 0, 5)
  const uint32_t xrgb = PackSwizzleDword3(2u, 1u, 0u, 5u);
  CHECK(DecodeSwizzleChannel(xrgb, 0u) == 2u);
  CHECK(DecodeSwizzleChannel(xrgb, 1u) == 1u);
  CHECK(DecodeSwizzleChannel(xrgb, 2u) == 0u);
  CHECK(DecodeSwizzleChannel(xrgb, 3u) == 5u);

  // Values 6 and 7 clamp to 5, and out-of-range channel_idx >= 4 is safe.
  const uint32_t clamp_test = PackSwizzleDword3(6u, 7u, 4u, 5u);
  CHECK(DecodeSwizzleChannel(clamp_test, 0u) == 5u);
  CHECK(DecodeSwizzleChannel(clamp_test, 1u) == 5u);
  CHECK(DecodeSwizzleChannel(clamp_test, 4u) <= 5u);
  CHECK(DecodeSwizzleChannel(clamp_test, 99u) <= 5u);
}

void TestDecodeSamplerKey() {
  // Clamp-to-edge (u=2, v=2, w=2) + linear (mag=1, min=1)
  {
    const uint32_t dword0 = (2u << 10u) | (2u << 13u) | (2u << 16u);
    const uint32_t dword3 = (1u << 19u) | (1u << 21u);
    const NativeSamplerKey s = DecodeSamplerKey(dword0, dword3);
    CHECK(s.clamp_u == 2u);
    CHECK(s.clamp_v == 2u);
    CHECK(s.clamp_w == 2u);
    CHECK(s.mag_linear == 1u);
    CHECK(s.min_linear == 1u);
  }

  // Wrap/Repeat (u=0, v=0, w=0) + point (mag=0, min=0)
  {
    const uint32_t dword0 = (0u << 10u) | (0u << 13u) | (0u << 16u);
    const uint32_t dword3 = (0u << 19u) | (0u << 21u);
    const NativeSamplerKey s = DecodeSamplerKey(dword0, dword3);
    CHECK(s.clamp_u == 0u);
    CHECK(s.clamp_v == 0u);
    CHECK(s.clamp_w == 0u);
    CHECK(s.mag_linear == 0u);
    CHECK(s.min_linear == 0u);
  }

  // Mixed clamp/filter + neighbor bits set (ensure no bitfield bleed)
  {
    const uint32_t dword0 = 0xFFF80000u | (6u << 16u) | (7u << 13u) | (1u << 10u) | 0x3FFu;
    const uint32_t dword3 = 0xFF800000u | (1u << 19u) | (0u << 21u) | 0x7FFFFu;
    const NativeSamplerKey s = DecodeSamplerKey(dword0, dword3);
    CHECK(s.clamp_u == 1u);
    CHECK(s.clamp_v == 7u);
    CHECK(s.clamp_w == 6u);
    CHECK(s.mag_linear == 1u);
    CHECK(s.min_linear == 0u);
    // dword3 top bits have mip_filter=3 (kUseFetchConst->2) and aniso_filter=7 (kUseFetchConst->0).
    CHECK(s.mip_filter == 2u);
    CHECK(s.aniso_filter == 0u);
    CHECK(s.min_lod == 0u);
    CHECK(s.max_lod == 0u);
  }

  // Full 4-arg DecodeSamplerKey: mip_filter, aniso_filter, min_lod, max_lod, neighbor isolation.
  {
    const uint32_t dword0 = (0u << 10u) | (1u << 13u) | (2u << 16u);
    for (uint32_t mf = 0u; mf <= 3u; ++mf) {
      for (uint32_t af = 0u; af <= 7u; ++af) {
        const uint32_t dword3 = (1u << 19u) | (1u << 21u) | (mf << 23u) | (af << 25u) | 0xF007FFFFu;
        const uint32_t dword4 = 0xFFFFFC03u | (2u << 2u) | (9u << 6u);
        const NativeSamplerKey s = DecodeSamplerKey(dword0, dword3, dword4, true);
        CHECK(s.mip_filter == (mf <= 2u ? mf : 2u));
        CHECK(s.aniso_filter == (af <= 5u ? af : 0u));
        CHECK(s.min_lod == 2u);
        CHECK(s.max_lod == 9u);
      }
    }
  }

  // max_lod < min_lod clamps max_lod up to min_lod.
  {
    const uint32_t dword3 = (1u << 19u) | (1u << 21u) | (1u << 23u) | (4u << 25u);
    const uint32_t dword4 = (7u << 2u) | (3u << 6u);
    const NativeSamplerKey s = DecodeSamplerKey(0u, dword3, dword4, true);
    CHECK(s.mip_filter == 1u);
    CHECK(s.aniso_filter == 4u);
    CHECK(s.min_lod == 7u);
    CHECK(s.max_lod == 7u);
  }

  // allow_mips = false forces kBaseMap (2), aniso = 0, min_lod = 0, max_lod = 0.
  {
    const uint32_t dword0 = (2u << 10u) | (0u << 13u) | (1u << 16u);
    const uint32_t dword3 = (1u << 19u) | (1u << 21u) | (1u << 23u) | (5u << 25u);
    const uint32_t dword4 = (1u << 2u) | (11u << 6u);
    const NativeSamplerKey s = DecodeSamplerKey(dword0, dword3, dword4, false);
    CHECK(s.clamp_u == 2u && s.clamp_v == 0u && s.clamp_w == 1u);
    CHECK(s.mag_linear == 1u && s.min_linear == 1u);
    CHECK(s.mip_filter == 2u);
    CHECK(s.aniso_filter == 0u);
    CHECK(s.min_lod == 0u);
    CHECK(s.max_lod == 0u);
  }

  // NativeSamplerKey equality distinguishes mip_filter, aniso_filter, min_lod, max_lod.
  {
    const NativeSamplerKey base{2u, 2u, 2u, 1u, 1u, 1u, 3u, 0u, 8u};
    NativeSamplerKey a = base;
    CHECK(a == base);
    a.mip_filter = 0u;
    CHECK(!(a == base));
    a = base;
    a.aniso_filter = 5u;
    CHECK(!(a == base));
    a = base;
    a.min_lod = 1u;
    CHECK(!(a == base));
    a = base;
    a.max_lod = 7u;
    CHECK(!(a == base));
  }
}

void TestCoalesceTextureUploads() {
  std::vector<TextureUploadCmd> pending;
  pending.push_back(TextureUploadCmd{
      1u, 16u, 16u, 64u, NativeTextureFormat::kR8G8B8A8Unorm, {0x11u, 0x22u}});
  pending.push_back(TextureUploadCmd{
      2u, 32u, 32u, 32u, NativeTextureFormat::kR8Unorm, {0x33u}});

  std::vector<TextureUploadCmd> incoming;
  incoming.push_back(TextureUploadCmd{
      1u, 64u, 64u, 256u, NativeTextureFormat::kR8G8B8A8Unorm, {0x44u, 0x55u, 0x66u}});
  incoming.push_back(TextureUploadCmd{
      3u, 8u, 8u, 16u, NativeTextureFormat::kBc1RgbaUnorm, {0x77u}});

  CoalesceTextureUploads(pending, std::move(incoming));
  CHECK(pending.size() == 3u);
  CHECK(pending[0].key == 1u);
  CHECK(pending[0].width == 64u);
  CHECK(pending[0].pixels == (std::vector<uint8_t>{0x44u, 0x55u, 0x66u}));
  CHECK(pending[1].key == 2u);
  CHECK(pending[1].pixels == (std::vector<uint8_t>{0x33u}));
  CHECK(pending[2].key == 3u);
  CHECK(pending[2].format == NativeTextureFormat::kBc1RgbaUnorm);
  CHECK(pending[2].pixels == (std::vector<uint8_t>{0x77u}));

  // O(1) map-indexed coalescing path (> 16 entries): preserves insertion order & latest payloads.
  {
    std::vector<TextureUploadCmd> large_pending;
    for (uint64_t k = 1u; k <= 40u; ++k) {
      large_pending.push_back(TextureUploadCmd{
          k, 16u, 16u, 64u, NativeTextureFormat::kR8G8B8A8Unorm,
          {static_cast<uint8_t>(k), 0x01u}});
    }
    std::vector<TextureUploadCmd> large_in;
    // Update first, middle, last, duplicate incoming key (latest wins), plus 15 new keys.
    large_in.push_back(TextureUploadCmd{
        1u, 32u, 32u, 128u, NativeTextureFormat::kR8G8B8A8Unorm, {0xA1u}});
    large_in.push_back(TextureUploadCmd{
        20u, 64u, 64u, 256u, NativeTextureFormat::kR8G8B8A8Unorm, {0xB1u}});
    large_in.push_back(TextureUploadCmd{
        20u, 128u, 128u, 512u, NativeTextureFormat::kR8G8B8A8Unorm, {0xB2u}});
    large_in.push_back(TextureUploadCmd{
        40u, 8u, 8u, 32u, NativeTextureFormat::kR8Unorm, {0xC1u}});
    for (uint64_t k = 41u; k <= 55u; ++k) {
      large_in.push_back(TextureUploadCmd{
          k, 4u, 4u, 16u, NativeTextureFormat::kBc1RgbaUnorm,
          {static_cast<uint8_t>(k), 0x02u}});
    }
    large_in.push_back(TextureUploadCmd{
        45u, 4u, 4u, 16u, NativeTextureFormat::kBc1RgbaUnorm, {0xFEu}});

    CoalesceTextureUploads(large_pending, std::move(large_in));
    CHECK(large_in.empty());
    CHECK(large_pending.size() == 55u);
    for (uint64_t i = 0u; i < 55u; ++i) {
      CHECK(large_pending[static_cast<size_t>(i)].key == i + 1u);
    }
    CHECK(large_pending[0].width == 32u &&
          large_pending[0].pixels == (std::vector<uint8_t>{0xA1u}));
    CHECK(large_pending[1].pixels == (std::vector<uint8_t>{2u, 0x01u}));
    CHECK(large_pending[19].width == 128u &&
          large_pending[19].pixels == (std::vector<uint8_t>{0xB2u}));
    CHECK(large_pending[39].width == 8u &&
          large_pending[39].pixels == (std::vector<uint8_t>{0xC1u}));
    CHECK(large_pending[44].pixels == (std::vector<uint8_t>{0xFEu}));
    CHECK(large_pending[54].pixels == (std::vector<uint8_t>{55u, 0x02u}));
  }

  // TextureUploadCmd mip metadata defaults & preservation through CoalesceTextureUploads.
  {
    TextureUploadCmd mipped{};
    CHECK(mipped.mip_count == 1u);
    CHECK(mipped.mip_phys_addr == 0u);
    CHECK(mipped.mips.empty());
    mipped.key = 77u;
    mipped.width = 16u;
    mipped.height = 16u;
    mipped.row_pitch_bytes = 64u;
    mipped.format = NativeTextureFormat::kR8G8B8A8Unorm;
    mipped.mip_count = 2u;
    mipped.mip_phys_addr = 0x5000u;
    mipped.mips.push_back(TextureUploadCmd::MipSliceDesc{16u, 16u, 1u, 64u, 1024u, 0u});
    mipped.mips.push_back(TextureUploadCmd::MipSliceDesc{8u, 8u, 1u, 32u, 256u, 1024u});
    mipped.pixels.assign(1280u, 0xABu);

    std::vector<TextureUploadCmd> dst;
    std::vector<TextureUploadCmd> src;
    src.push_back(std::move(mipped));
    CoalesceTextureUploads(dst, std::move(src));
    CHECK(dst.size() == 1u);
    CHECK(dst[0].mip_count == 2u);
    CHECK(dst[0].mip_phys_addr == 0x5000u);
    CHECK(dst[0].mips.size() == 2u);
    CHECK(dst[0].mips[1].width == 8u && dst[0].mips[1].height == 8u &&
          dst[0].mips[1].data_offset == 1024u);
  }
}

void TestParseSwapPostEffect() {
  CHECK(ParseSwapPostEffect("none") == NativePostEffect::kNone);
  CHECK(ParseSwapPostEffect("") == NativePostEffect::kNone);
  CHECK(ParseSwapPostEffect("fxaa") == NativePostEffect::kFxaa);
  CHECK(ParseSwapPostEffect("fxaa_extreme") == NativePostEffect::kFxaaExtreme);
  CHECK(ParseSwapPostEffect("FXAA") == NativePostEffect::kNone);
  CHECK(ParseSwapPostEffect("fxaa_ultra") == NativePostEffect::kNone);
  CHECK(ParseSwapPostEffect("smaa") == NativePostEffect::kNone);
  CHECK(ParseSwapPostEffect(" fxaa ") == NativePostEffect::kNone);
}

void TestPackRgba8ToRgbx8() {
  // 1. Tightly packed 2x2: preserves RGB, forces every alpha byte to 0xFF.
  {
    const uint8_t src[16] = {
        0x10u, 0x20u, 0x30u, 0x00u,  // (0, 0)
        0x40u, 0x50u, 0x60u, 0x12u,  // (1, 0)
        0x70u, 0x80u, 0x90u, 0x7Fu,  // (0, 1)
        0xA0u, 0xB0u, 0xC0u, 0xFEu,  // (1, 1)
    };
    std::vector<uint8_t> out(40u, 0x55u);
    CHECK(PackRgba8ToRgbx8(src, 8u, 2u, 2u, out));
    const std::vector<uint8_t> expected = {
        0x10u, 0x20u, 0x30u, 0xFFu,
        0x40u, 0x50u, 0x60u, 0xFFu,
        0x70u, 0x80u, 0x90u, 0xFFu,
        0xA0u, 0xB0u, 0xC0u, 0xFFu,
    };
    CHECK(out == expected);
  }

  // 2. Padded row pitch (src_row_pitch > width * 4): strips row padding and forces alpha to 0xFF.
  {
    const uint32_t w = 3u;
    const uint32_t h = 2u;
    const uint32_t pitch = 20u;  // 12 active bytes + 8 padding bytes per row
    std::vector<uint8_t> src(pitch * h, 0xDEu);
    // Row 0 pixels
    const uint8_t row0[12] = {
        0x01u, 0x02u, 0x03u, 0x04u,
        0x11u, 0x12u, 0x13u, 0x00u,
        0x21u, 0x22u, 0x23u, 0x80u,
    };
    // Row 1 pixels
    const uint8_t row1[12] = {
        0x31u, 0x32u, 0x33u, 0x01u,
        0x41u, 0x42u, 0x43u, 0xAAu,
        0x51u, 0x52u, 0x53u, 0xFFu,
    };
    std::memcpy(src.data(), row0, sizeof(row0));
    std::memcpy(src.data() + pitch, row1, sizeof(row1));

    std::vector<uint8_t> out;
    CHECK(PackRgba8ToRgbx8(src.data(), pitch, w, h, out));
    const std::vector<uint8_t> expected = {
        0x01u, 0x02u, 0x03u, 0xFFu,
        0x11u, 0x12u, 0x13u, 0xFFu,
        0x21u, 0x22u, 0x23u, 0xFFu,
        0x31u, 0x32u, 0x33u, 0xFFu,
        0x41u, 0x42u, 0x43u, 0xFFu,
        0x51u, 0x52u, 0x53u, 0xFFu,
    };
    CHECK(out == expected);
  }

  // 3. Invalid inputs return false and leave `out_rgbx` completely untouched.
  {
    const uint8_t dummy[16] = {};
    const std::vector<uint8_t> sentinel = {0xAAu, 0xBBu, 0xCCu};
    std::vector<uint8_t> out = sentinel;

    CHECK(!PackRgba8ToRgbx8(nullptr, 8u, 2u, 2u, out));
    CHECK(out == sentinel);

    CHECK(!PackRgba8ToRgbx8(dummy, 8u, 0u, 2u, out));
    CHECK(out == sentinel);

    CHECK(!PackRgba8ToRgbx8(dummy, 8u, 2u, 0u, out));
    CHECK(out == sentinel);

    CHECK(!PackRgba8ToRgbx8(dummy, 0u, 0u, 0u, out));
    CHECK(out == sentinel);

    CHECK(!PackRgba8ToRgbx8(dummy, 7u, 2u, 2u, out));
    CHECK(out == sentinel);

    CHECK(!PackRgba8ToRgbx8(dummy, 0u, 1u, 1u, out));
    CHECK(out == sentinel);

    // Overflow dims (row_bytes > uint32_t / src_row_pitch, and huge width * height).
    CHECK(!PackRgba8ToRgbx8(dummy, 0xFFFFFFFFu, 0x40000000u, 1u, out));
    CHECK(out == sentinel);

    CHECK(!PackRgba8ToRgbx8(dummy, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, out));
    CHECK(out == sentinel);
  }
}

void TestComputeScaledAliasDims() {
  struct ScaleCase {
    uint32_t guest_w;
    uint32_t guest_h;
    uint32_t render_w;
    uint32_t render_h;
    uint32_t exp_w;
    uint32_t exp_h;
  };
  const ScaleCase cases[] = {
      // Full-screen 1280x720 aliases scale cleanly across 0.5x, 0.75x, 1x, 2x, 4x.
      {1280u, 720u, 640u, 360u, 640u, 360u},
      {1280u, 720u, 960u, 540u, 960u, 540u},
      {1280u, 720u, 1280u, 720u, 1280u, 720u},
      {1280u, 720u, 2560u, 1440u, 2560u, 1440u},
      {1280u, 720u, 5120u, 2880u, 5120u, 2880u},
      {1920u, 1080u, 2560u, 1440u, 2560u, 1440u},
      // Smaller offscreen RTs stay at exact guest dimensions.
      {64u, 64u, 2560u, 1440u, 64u, 64u},
      {256u, 256u, 5120u, 2880u, 256u, 256u},
      {320u, 180u, 640u, 360u, 320u, 180u},
      {320u, 720u, 2560u, 1440u, 320u, 720u},
      {1280u, 360u, 2560u, 1440u, 1280u, 360u},
      {1u, 1u, 2560u, 1440u, 1u, 1u},
      // Zero render extent falls back safely to guest dimensions.
      {1280u, 720u, 0u, 1440u, 1280u, 720u},
      {1280u, 720u, 2560u, 0u, 1280u, 720u},
  };
  for (const ScaleCase& c : cases) {
    uint32_t out_w = 0xDEADBEEFu;
    uint32_t out_h = 0xDEADBEEFu;
    ComputeScaledAliasDims(c.guest_w, c.guest_h, c.render_w, c.render_h, out_w, out_h);
    CHECK(out_w == c.exp_w);
    CHECK(out_h == c.exp_h);
  }

  // Offscreen RT scaling (reflections 50%, shadows 50%/200%) must affect only offscreen targets
  // >= 32x32, leaving full-screen (>= 1280x720) and tiny autofocus/probe targets (< 32) untouched.
  struct OffscreenScaleCase {
    uint32_t guest_w;
    uint32_t guest_h;
    uint32_t render_w;
    uint32_t render_h;
    uint32_t offscreen_pct;
    uint32_t exp_w;
    uint32_t exp_h;
  };
  const OffscreenScaleCase off_cases[] = {
      // Full-screen targets always use render_w x render_h (including native ultrawide).
      {1280u, 720u, 1706u, 720u, 50u, 1706u, 720u},
      {1280u, 720u, 5120u, 1440u, 200u, 5120u, 1440u},
      // Water/mirror reflection RTs at 50% and 100%.
      {512u, 512u, 3840u, 2160u, 50u, 256u, 256u},
      {512u, 512u, 3840u, 2160u, 100u, 512u, 512u},
      {256u, 256u, 1280u, 720u, 50u, 128u, 128u},
      // Shadow RTs at 50%, 100%, 200%.
      {256u, 256u, 1280u, 720u, 200u, 512u, 512u},
      // Tiny targets (< 32) are never scaled down or up.
      {1u, 1u, 1280u, 720u, 50u, 1u, 1u},
      {16u, 16u, 1280u, 720u, 50u, 16u, 16u},
      {16u, 16u, 1280u, 720u, 200u, 16u, 16u},
      // Odd/small >= 32 offscreen dimensions clamp safely and stay even.
      {32u, 32u, 1280u, 720u, 50u, 16u, 16u},
  };
  for (const OffscreenScaleCase& c : off_cases) {
    uint32_t out_w = 0xDEADBEEFu;
    uint32_t out_h = 0xDEADBEEFu;
    ComputeScaledAliasDims(c.guest_w, c.guest_h, c.render_w, c.render_h, out_w, out_h,
                           c.offscreen_pct);
    CHECK(out_w == c.exp_w);
    CHECK(out_h == c.exp_h);
  }
}

void TestComputeScaledResolveDestRect() {
  // 1. Full rect (no src_rect, no dest_point) at 0.5x, 1x, 4x.
  {
    const ScaledRect r_half =
        ComputeScaledResolveDestRect(1280u, 720u, 640u, 360u, false, nullptr, false, nullptr);
    CHECK((r_half == ScaledRect{0, 0, 640, 360}));
    const ScaledRect r_1x =
        ComputeScaledResolveDestRect(1280u, 720u, 1280u, 720u, false, nullptr, false, nullptr);
    CHECK((r_1x == ScaledRect{0, 0, 1280, 720}));
    const ScaledRect r_4x =
        ComputeScaledResolveDestRect(1280u, 720u, 5120u, 2880u, false, nullptr, false, nullptr);
    CHECK((r_4x == ScaledRect{0, 0, 5120, 2880}));
  }

  // 2. Full-screen src_rect (EndTiling style) resolves to exact full scaled target.
  {
    const int32_t full_src[4] = {0, 0, 1280, 720};
    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 640u, 360u, true, full_src, false, nullptr) ==
           ScaledRect{0, 0, 640, 360}));
    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 960u, 540u, true, full_src, false, nullptr) ==
           ScaledRect{0, 0, 960, 540}));
    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 5120u, 2880u, true, full_src, false,
                                        nullptr) == ScaledRect{0, 0, 5120, 2880}));
  }

  // 3. Sub-rect + dest point scaled proportionally at 0.5x, 1x, 4x.
  {
    const int32_t src_rect[4] = {10, 20, 330, 200};  // 320x180
    const int32_t dest_pt[2] = {100, 50};
    const ScaledRect r_half =
        ComputeScaledResolveDestRect(1280u, 720u, 640u, 360u, true, src_rect, true, dest_pt);
    CHECK((r_half == ScaledRect{50, 25, 160, 90}));

    const ScaledRect r_1x =
        ComputeScaledResolveDestRect(1280u, 720u, 1280u, 720u, true, src_rect, true, dest_pt);
    CHECK((r_1x == ScaledRect{100, 50, 320, 180}));

    const ScaledRect r_4x =
        ComputeScaledResolveDestRect(1280u, 720u, 5120u, 2880u, true, src_rect, true, dest_pt);
    CHECK((r_4x == ScaledRect{400, 200, 1280, 720}));
  }

  // 4. Dest point only (fills remainder of destination).
  {
    const int32_t dest_pt[2] = {640, 360};
    const ScaledRect r_4x =
        ComputeScaledResolveDestRect(1280u, 720u, 5120u, 2880u, false, nullptr, true, dest_pt);
    CHECK((r_4x == ScaledRect{2560, 1440, 2560, 1440}));
  }

  // 5. Clamped OOB coords, negative dest points, inverted rects, and zero dims.
  {
    const int32_t neg_pt[2] = {-50, -30};
    const int32_t big_src[4] = {0, 0, 2000, 1000};
    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 2560u, 1440u, true, big_src, true, neg_pt) ==
           ScaledRect{0, 0, 2560, 1440}));

    const int32_t oob_pt[2] = {1500, 100};
    const int32_t small_src[4] = {0, 0, 100, 100};
    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 2560u, 1440u, true, small_src, true, oob_pt) ==
           ScaledRect{0, 0, 0, 0}));

    const int32_t partial_pt[2] = {1180, 620};
    const int32_t clip_src[4] = {0, 0, 400, 400};
    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 2560u, 1440u, true, clip_src, true,
                                        partial_pt) == ScaledRect{2360, 1240, 200, 200}));

    const int32_t inv_src[4] = {300, 200, 100, 200};
    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 1280u, 720u, true, inv_src, false, nullptr) ==
           ScaledRect{0, 0, 0, 0}));

    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 0u, 720u, false, nullptr, false, nullptr) ==
           ScaledRect{0, 0, 0, 0}));
    CHECK((ComputeScaledResolveDestRect(1280u, 720u, 1280u, 0u, false, nullptr, false, nullptr) ==
           ScaledRect{0, 0, 0, 0}));
  }
}

void TestResolveGuestSurfaceDims() {
  using doa4::native_render::ResolveGuestSurfaceDims;
  uint32_t w = 0u;
  uint32_t h = 0u;
  uint32_t d = 0u;

  // Standalone Xbox 360 D3DSurface sentinel (e.g., Alpha-152 CharSelect DS 0x400F8C40).
  ResolveGuestSurfaceDims(0x03FFFFFFu, 0x00000200u, 512u, 512u, w, h, &d);
  CHECK(w == 512u && h == 512u && d == 1u);

  ResolveGuestSurfaceDims(0x03FFFFFFu, 0x00000400u, 640u, 360u, w, h, &d);
  CHECK(w == 640u && h == 360u && d == 1u);

  ResolveGuestSurfaceDims(0x03FFFFFFu, 0x00000600u, 1280u, 720u, w, h, nullptr);
  CHECK(w == 1280u && h == 720u);

  // Without fallback dimensions, preserve raw decode so regular texture queries are unchanged.
  ResolveGuestSurfaceDims(0x03FFFFFFu, 0x00000200u, 0u, 0u, w, h, &d);
  CHECK(w == 8192u && h == 8192u && d == 1u);

  // Normal 2D D3DTexture: 1280x720 = ((719 << 13) | 1279).
  ResolveGuestSurfaceDims((719u << 13u) | 1279u, 0x00000200u, 64u, 64u, w, h, &d);
  CHECK(w == 1280u && h == 720u && d == 1u);

  // Normal 3D D3DTexture (fetch5 dim bits 0x400): 32x16x8.
  ResolveGuestSurfaceDims((7u << 22u) | (15u << 11u) | 31u, 0x00000400u, 64u, 64u, w, h, &d);
  CHECK(w == 32u && h == 16u && d == 8u);

  // Normal Cube D3DTexture (fetch5 dim bits 0x600): 256x256x6.
  ResolveGuestSurfaceDims((255u << 13u) | 255u, 0x00000600u, 64u, 64u, w, h, &d);
  CHECK(w == 256u && h == 256u && d == 6u);
}

void TestXbox360GammaRampDecode() {
  static_assert(kXboxGammaRampBytes == 1536u);
  CHECK(kXboxGammaRampBytes == 1536u);

  // 1. Identity LUT fills R=G=B=round(i * 65535 / 255) and A=65535.
  {
    uint16_t lut[256u * 4u] = {};
    FillIdentityXboxGammaLutRgba16(lut);
    for (uint32_t i = 0u; i < 256u; ++i) {
      const uint16_t expected = static_cast<uint16_t>((i * 65535u + 127u) / 255u);
      CHECK(lut[i * 4u + 0u] == expected);
      CHECK(lut[i * 4u + 1u] == expected);
      CHECK(lut[i * 4u + 2u] == expected);
      CHECK(lut[i * 4u + 3u] == 65535u);
    }
    CHECK(lut[0u] == 0u);
    CHECK(lut[128u * 4u] == 32896u);
    CHECK(lut[255u * 4u] == 65535u);
  }

  // 2. Null or truncated ramp (< 1536 bytes) returns false and falls back to identity LUT.
  {
    uint16_t expected_id[256u * 4u] = {};
    FillIdentityXboxGammaLutRgba16(expected_id);
    uint16_t out[256u * 4u] = {};
    std::memset(out, 0xAA, sizeof(out));
    CHECK(!DecodeXbox360GammaRampToRgba16Unorm(nullptr, kXboxGammaRampBytes, out));
    CHECK(std::memcmp(out, expected_id, sizeof(out)) == 0);

    std::vector<uint8_t> short_ramp(kXboxGammaRampBytes, 0xFFu);
    for (size_t len : {size_t{0u}, size_t{512u}, size_t{1535u}}) {
      std::memset(out, 0x55, sizeof(out));
      CHECK(!DecodeXbox360GammaRampToRgba16Unorm(short_ramp.data(), len, out));
      CHECK(std::memcmp(out, expected_id, sizeof(out)) == 0);
    }
  }

  // 3. Valid 1536-byte big-endian planar ramp (R@0, G@512, B@1024), verifying top-10-bit
  //    extraction (be16 >> 6) matching sub_82761560 DC_LUT_30_COLOR and ignoring low 6 bits.
  {
    std::vector<uint8_t> ramp(kXboxGammaRampBytes, 0u);
    std::vector<uint8_t> ramp_with_low_bits(kXboxGammaRampBytes, 0u);
    auto write_be16 = [](std::vector<uint8_t>& buf, size_t off, uint16_t v) {
      buf[off + 0u] = static_cast<uint8_t>((v >> 8u) & 0xFFu);
      buf[off + 1u] = static_cast<uint8_t>(v & 0xFFu);
    };
    for (uint32_t i = 0u; i < 256u; ++i) {
      const uint16_t r10 = static_cast<uint16_t>((i * 4u) & 0x3FFu);
      const uint16_t g10 = static_cast<uint16_t>(1023u - ((i * 4u) & 0x3FFu));
      const uint16_t b10 = static_cast<uint16_t>((i == 0u) ? 0u : (i == 255u ? 1023u : (i * 3u)));
      write_be16(ramp, static_cast<size_t>(i) * 2u, static_cast<uint16_t>(r10 << 6u));
      write_be16(ramp, 512u + static_cast<size_t>(i) * 2u, static_cast<uint16_t>(g10 << 6u));
      write_be16(ramp, 1024u + static_cast<size_t>(i) * 2u, static_cast<uint16_t>(b10 << 6u));

      write_be16(ramp_with_low_bits, static_cast<size_t>(i) * 2u,
                 static_cast<uint16_t>((r10 << 6u) | 0x3Fu));
      write_be16(ramp_with_low_bits, 512u + static_cast<size_t>(i) * 2u,
                 static_cast<uint16_t>((g10 << 6u) | 0x2Au));
      write_be16(ramp_with_low_bits, 1024u + static_cast<size_t>(i) * 2u,
                 static_cast<uint16_t>((b10 << 6u) | 0x15u));
    }

    uint16_t out_clean[256u * 4u] = {};
    uint16_t out_low[256u * 4u] = {};
    CHECK(DecodeXbox360GammaRampToRgba16Unorm(ramp.data(), ramp.size(), out_clean));
    CHECK(DecodeXbox360GammaRampToRgba16Unorm(ramp_with_low_bits.data(),
                                              ramp_with_low_bits.size(), out_low));
    CHECK(std::memcmp(out_clean, out_low, sizeof(out_clean)) == 0);

    for (uint32_t i = 0u; i < 256u; ++i) {
      const uint32_t r10 = (i * 4u) & 0x3FFu;
      const uint32_t g10 = 1023u - ((i * 4u) & 0x3FFu);
      const uint32_t b10 = (i == 0u) ? 0u : (i == 255u ? 1023u : (i * 3u));
      CHECK(out_clean[i * 4u + 0u] == static_cast<uint16_t>((r10 * 65535u + 511u) / 1023u));
      CHECK(out_clean[i * 4u + 1u] == static_cast<uint16_t>((g10 * 65535u + 511u) / 1023u));
      CHECK(out_clean[i * 4u + 2u] == static_cast<uint16_t>((b10 * 65535u + 511u) / 1023u));
      CHECK(out_clean[i * 4u + 3u] == 65535u);
    }
    CHECK(out_clean[0u * 4u + 0u] == 0u);
    CHECK(out_clean[0u * 4u + 1u] == 65535u);
    CHECK(out_clean[255u * 4u + 2u] == 65535u);

    // Extra trailing bytes are allowed and ignored.
    ramp.resize(2048u, 0xCCu);
    uint16_t out_extra[256u * 4u] = {};
    CHECK(DecodeXbox360GammaRampToRgba16Unorm(ramp.data(), ramp.size(), out_extra));
    CHECK(std::memcmp(out_clean, out_extra, sizeof(out_clean)) == 0);
  }
}

}  // namespace

int main() {
  TestOffsets();
  TestClassify2DShader();
  TestUnpackImmediateVertices();
  TestDecodeBlendState();
  TestDecodeSwizzle();
  TestDecodeSamplerKey();
  TestCoalesceTextureUploads();
  TestParseSwapPostEffect();
  TestPackRgba8ToRgbx8();
  TestComputeScaledAliasDims();
  TestComputeScaledResolveDestRect();
  TestResolveGuestSurfaceDims();
  TestXbox360GammaRampDecode();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
