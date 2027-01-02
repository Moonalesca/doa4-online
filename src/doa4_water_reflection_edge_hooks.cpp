// Guest hooks for flat planar-reflection water passes (sub_827160F8 init, sub_827179D0 bind).
// See src/doa4_water_reflection_edge.h for the shader/sampler analysis and netplay/rollback invariants.

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#include <rex/savestate.h>

#include "doa4_water_reflection_edge.h"
#include "doa4_water_reflection_pass_scope.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "render/doa4_native_capture.h"
#include "render/doa4_native_config.h"
#include "render/doa4_native_driver.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_82474658);
REX_EXTERN(__imp__sub_826C64B0);
REX_EXTERN(__imp__sub_826C6960);
REX_EXTERN(__imp__sub_827160F8);
REX_EXTERN(__imp__sub_827179D0);
REX_EXTERN(__imp__sub_8274C998);
REX_EXTERN(__imp__sub_8274E590);
REX_EXTERN(__imp__sub_8274E6B0);
REX_EXTERN(__imp__sub_82751628);
REX_EXTERN(__imp__sub_827516E0);
REX_EXTERN(__imp__sub_827662C0);
}

namespace {

namespace wre = doa4::water_reflection_edge;

std::atomic<bool> g_logged_override{false};
std::atomic<bool> g_shader_patch_refused{false};
std::atomic<uint32_t> g_patched_vs_ptr{0};
std::atomic<uint32_t> g_patched_ps_ptr{0};

// Dedicated 512x512 planar reflection resources (auto-scaled to 1024x1024 at 2x / 1536x1536 at 3x by ReXGlue).
// Publication order: store color_rt, depth_rt, color_base first (relaxed), then release-store refl_tex.
// Readers acquire-load refl_tex first and check != 0 before reading the other fields.
std::atomic<bool> g_hires_refl_refused{false};
std::atomic<uint32_t> g_hires_color_rt{0};
std::atomic<uint32_t> g_hires_depth_rt{0};
std::atomic<uint32_t> g_hires_color_base{0};
std::atomic<uint32_t> g_hires_refl_tex{0};
std::atomic<uint32_t> g_last_replaced_xpr_tex{0};
thread_local bool t_hires_resolve_active = false;

struct ScopedPpcContextRestore {
  PPCContext& ctx;
  PPCContext saved;
  uint32_t saved_csr;

  explicit ScopedPpcContextRestore(PPCContext& c) : ctx(c), saved(c), saved_csr(c.fpscr.GetCSR()) {}
  ~ScopedPpcContextRestore() {
    ctx = saved;
    ctx.fpscr.SetCSR(saved_csr);
  }
  ScopedPpcContextRestore(const ScopedPpcContextRestore&) = delete;
  ScopedPpcContextRestore& operator=(const ScopedPpcContextRestore&) = delete;
};

uint32_t CreateGuestShaderFromBlob(PPCContext& ctx,
                                   uint8_t* base,
                                   std::span<const uint8_t> blob,
                                   bool is_vertex_shader) {
  if (blob.empty() || blob.size() > 2048u) return 0u;
  ScopedPpcContextRestore restore(ctx);

  ctx.r1.u64 -= 4096u;
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, ctx.r1.u32), sizeof(uint32_t));
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, ctx.r1.u32),
                                        restore.saved.r1.u32);
  const uint32_t source = ctx.r1.u32 + 256u;
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, source), blob.size());
  std::memcpy(rex::memory::GuestPtr(base, source), blob.data(), blob.size());
  ctx.r3.u64 = source;
  if (is_vertex_shader) {
    sub_82751AF0(ctx, base);
  } else {
    sub_827517E8(ctx, base);
  }
  return ctx.r3.u32;
}

void ReleaseGuestShader(PPCContext& ctx, uint8_t* base, uint32_t shader_ptr, bool is_vertex_shader) {
  if (shader_ptr == 0u) return;
  ScopedPpcContextRestore restore(ctx);

  // Isolate the callee's PPC64 red zone (288 B) and stack frame from the caller's stack.
  ctx.r1.u64 -= 512u;
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, ctx.r1.u32), sizeof(uint32_t));
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, ctx.r1.u32),
                                        restore.saved.r1.u32);
  ctx.r3.u64 = shader_ptr;
  if (is_vertex_shader) {
    __imp__sub_827516E0(ctx, base);
  } else {
    __imp__sub_82751628(ctx, base);
  }
}

void InstallProjectiveWaterShadersIfNeeded(PPCContext& ctx, uint8_t* base, bool freshly_created) {
  if (g_shader_patch_refused.load(std::memory_order_acquire)) return;

  const uint32_t cur_vs = rex::memory::load_and_swap<uint32_t>(
      rex::memory::GuestPtr(base, wre::kWaterVsSlotAddr));
  const uint32_t cur_ps = rex::memory::load_and_swap<uint32_t>(
      rex::memory::GuestPtr(base, wre::kWaterPsSlotAddr));
  if (cur_vs == 0u || cur_ps == 0u) return;

  const uint32_t cached_vs = g_patched_vs_ptr.load(std::memory_order_acquire);
  const uint32_t cached_ps = g_patched_ps_ptr.load(std::memory_order_acquire);
  if (cur_vs == cached_vs && cur_ps == cached_ps) {
    return;
  }

  uint32_t new_vs = cached_vs;
  uint32_t new_ps = cached_ps;
  const bool reusing_cached = (new_vs != 0u && new_ps != 0u);
  if (!reusing_cached) {
    const std::span<const uint8_t> retail_vs(
        rex::memory::GuestPtr(base, wre::kWaterVsBlobAddr), wre::kWaterVsTotalSize);
    const std::span<const uint8_t> retail_ps(
        rex::memory::GuestPtr(base, wre::kWaterPsBlobAddr), wre::kWaterPsTotalSize);

    const auto patched_vs_blob = wre::DeriveProjectiveWaterVertexShader(retail_vs);
    const auto patched_ps_blob = wre::DeriveProjectiveWaterPixelShader(retail_ps);
    if (patched_vs_blob.empty() || patched_ps_blob.empty()) {
      g_shader_patch_refused.store(true, std::memory_order_release);
      REXLOG_ERROR("[doa4][WATER] projective water shader SHA-256 mismatch; keeping native shaders");
      return;
    }

    new_vs = CreateGuestShaderFromBlob(ctx, base, patched_vs_blob, true);
    new_ps = new_vs != 0u ? CreateGuestShaderFromBlob(ctx, base, patched_ps_blob, false) : 0u;
    if (new_vs == 0u || new_ps == 0u) {
      ReleaseGuestShader(ctx, base, new_vs, true);
      ReleaseGuestShader(ctx, base, new_ps, false);
      g_shader_patch_refused.store(true, std::memory_order_release);
      REXLOG_ERROR("[doa4][WATER] projective water shader allocation failed; keeping native shaders");
      return;
    }

    g_patched_vs_ptr.store(new_vs, std::memory_order_release);
    g_patched_ps_ptr.store(new_ps, std::memory_order_release);
  }

  // Atomic matched-pair install: both VS and PS succeed before either slot is updated.
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, wre::kWaterVsSlotAddr), sizeof(uint32_t));
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, wre::kWaterVsSlotAddr), new_vs);
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, wre::kWaterPsSlotAddr), sizeof(uint32_t));
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, wre::kWaterPsSlotAddr), new_ps);

  // Only free the superseded retail objects when they were just created in this sub_827160F8 call
  // (never bound, never cached in g_gfx_ShaderStateCache, never captured in a rollback snapshot).
  if (freshly_created && cur_vs != new_vs && cur_ps != new_ps) {
    ReleaseGuestShader(ctx, base, cur_vs, true);
    ReleaseGuestShader(ctx, base, cur_ps, false);
  }
  if (!reusing_cached) {
    REXLOG_INFO(
        "[doa4][WATER] installed projective-UV planar reflection shaders (VS=0x{:08X}, PS=0x{:08X})",
        new_vs, new_ps);
  }
}

void ReleaseGuestD3dResource(PPCContext& ctx, uint8_t* base, uint32_t resource_ptr) {
  if (resource_ptr == 0u) return;
  ScopedPpcContextRestore restore(ctx);
  ctx.r1.u64 -= 512u;
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, ctx.r1.u32), sizeof(uint32_t));
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, ctx.r1.u32),
                                        restore.saved.r1.u32);
  ctx.r3.u64 = resource_ptr;
  __imp__sub_8274C998(ctx, base);
}

uint32_t CreateGuestRenderTarget(PPCContext& ctx,
                                 uint8_t* base,
                                 uint32_t width,
                                 uint32_t height,
                                 uint32_t format,
                                 uint32_t edram_base,
                                 uint32_t hiz_base) {
  ScopedPpcContextRestore restore(ctx);
  ctx.r1.u64 -= 512u;
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, ctx.r1.u32), sizeof(uint32_t));
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, ctx.r1.u32),
                                        restore.saved.r1.u32);
  const uint32_t params_addr = ctx.r1.u32 + 128u;
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, params_addr), 12u);
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, params_addr + 0u), edram_base);
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, params_addr + 4u), hiz_base);
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, params_addr + 8u), 0u);
  ctx.r3.u64 = width;
  ctx.r4.u64 = height;
  ctx.r5.u64 = format;
  ctx.r6.u64 = 0u;  // D3DMULTISAMPLE_NONE
  ctx.r7.u64 = params_addr;
  // Bypass np_session.cpp's sub_8274E6B0 hook: these transient targets never persist in .data at
  // frame boundaries, so they should not pollute g_rb_d3d_map with stage-order-dependent caller LRs.
  __imp__sub_8274E6B0(ctx, base);
  return ctx.r3.u32;
}

uint32_t CreateGuestRenderTargetTexture2D(PPCContext& ctx,
                                          uint8_t* base,
                                          uint32_t width,
                                          uint32_t height,
                                          uint32_t format) {
  ScopedPpcContextRestore restore(ctx);
  ctx.r1.u64 -= 512u;
  DOA4_RB_ANNOUNCE(rex::memory::GuestPtr(base, ctx.r1.u32), sizeof(uint32_t));
  rex::memory::store_and_swap<uint32_t>(rex::memory::GuestPtr(base, ctx.r1.u32),
                                        restore.saved.r1.u32);
  ctx.r3.u64 = width;
  ctx.r4.u64 = height;
  ctx.r5.u64 = 1u;  // depth
  ctx.r6.u64 = 1u;  // levels
  ctx.r7.u64 = 1u;  // D3DUSAGE_RENDERTARGET
  ctx.r8.u64 = format;
  ctx.r9.u64 = 0u;  // flags
  ctx.r10.u64 = 3u;  // D3DRTYPE_TEXTURE
  __imp__sub_8274E590(ctx, base);
  return ctx.r3.u32;
}

void EnsureHiResWaterReflectionTargets(PPCContext& ctx, uint8_t* base) {
  if (g_hires_refl_refused.load(std::memory_order_acquire)) return;
  if (g_hires_refl_tex.load(std::memory_order_acquire) != 0u) return;

  const uint32_t edram_base =
      rex::memory::load_and_swap<uint32_t>(rex::memory::GuestPtr(base, wre::kEdramBaseAddr));
  const uint32_t hiz_base =
      rex::memory::load_and_swap<uint32_t>(rex::memory::GuestPtr(base, wre::kEdramHizBaseAddr));
  const auto layout = wre::ComputeHiResReflectionEdramLayout(
      edram_base, wre::kHiResWaterReflectionExtent, wre::kHiResWaterReflectionExtent);
  if (!layout.fits) {
    g_hires_refl_refused.store(true, std::memory_order_release);
    REXLOG_WARN(
        "[doa4][WATER] 512x512 planar reflection targets do not fit EDRAM (base={}, need={}); keeping 256x256",
        edram_base, layout.total_tiles);
    return;
  }

  const uint32_t color_rt = CreateGuestRenderTarget(
      ctx, base, wre::kHiResWaterReflectionExtent, wre::kHiResWaterReflectionExtent,
      wre::kD3dFmtA8R8G8B8, layout.color_base, 0u);
  const uint32_t depth_rt =
      color_rt != 0u
          ? CreateGuestRenderTarget(ctx, base, wre::kHiResWaterReflectionExtent,
                                    wre::kHiResWaterReflectionExtent, wre::kD3dFmtD24S8,
                                    layout.depth_base, hiz_base)
          : 0u;
  const uint32_t refl_tex =
      depth_rt != 0u
          ? CreateGuestRenderTargetTexture2D(ctx, base, wre::kHiResWaterReflectionExtent,
                                             wre::kHiResWaterReflectionExtent, wre::kD3dFmtA8R8G8B8)
          : 0u;
  if (color_rt == 0u || depth_rt == 0u || refl_tex == 0u) {
    ReleaseGuestD3dResource(ctx, base, depth_rt);
    ReleaseGuestD3dResource(ctx, base, color_rt);
    g_hires_refl_refused.store(true, std::memory_order_release);
    REXLOG_ERROR("[doa4][WATER] 512x512 planar reflection target allocation failed; keeping 256x256");
    return;
  }

  g_hires_color_rt.store(color_rt, std::memory_order_relaxed);
  g_hires_depth_rt.store(depth_rt, std::memory_order_relaxed);
  g_hires_color_base.store(layout.color_base, std::memory_order_relaxed);
  g_hires_refl_tex.store(refl_tex, std::memory_order_release);
  REXLOG_INFO(
      "[doa4][WATER] allocated 512x512 planar reflection targets "
      "(color=0x{:08X} base={}, depth=0x{:08X} base={}, tex=0x{:08X})",
      color_rt, layout.color_base, depth_rt, layout.depth_base, refl_tex);
}

}  // namespace

namespace doa4::water_reflection_edge {

HiResPassScopeToken BeginHiResWaterReflectionPass(uint8_t* base) noexcept {
  HiResPassScopeToken tok{};
  if (!base) return tok;
  // Acquire-load the publication handle first so color_rt/depth_rt/color_base synchronize-with release.
  const uint32_t refl_tex = g_hires_refl_tex.load(std::memory_order_acquire);
  if (refl_tex == 0u) return tok;
  const uint32_t color_rt = g_hires_color_rt.load(std::memory_order_relaxed);
  const uint32_t depth_rt = g_hires_depth_rt.load(std::memory_order_relaxed);
  const uint32_t color_base = g_hires_color_base.load(std::memory_order_relaxed);
  const uint32_t cur_edram_base =
      rex::memory::load_and_swap<uint32_t>(rex::memory::GuestPtr(base, kEdramBaseAddr));
  if (!CanUseHiResReflectionAtEdramBase(cur_edram_base, color_base)) {
    return tok;
  }

  uint8_t* const fields =
      rex::memory::GuestPtr(base, kMirrorPassObjAddr + kMirrorPassWidthOffset);
  tok.engaged = EngageHiResReflectionPassFields(
      fields, kHiResWaterReflectionExtent, depth_rt, color_rt, &t_hires_resolve_active,
      &tok.saved_bytes,
      []([[maybe_unused]] uint8_t* p, [[maybe_unused]] std::size_t n) noexcept {
        DOA4_RB_ANNOUNCE(p, n);
      });
  if (tok.engaged) {
    tok.mirror_pass_fields = fields;
  }
  return tok;
}

void EndHiResWaterReflectionPass(const HiResPassScopeToken& token) noexcept {
  if (!token.engaged || !token.mirror_pass_fields) return;
  RestoreHiResReflectionPassFields(
      token.mirror_pass_fields, token.saved_bytes, &t_hires_resolve_active,
      []([[maybe_unused]] uint8_t* p, [[maybe_unused]] std::size_t n) noexcept {
        DOA4_RB_ANNOUNCE(p, n);
      });
}

}  // namespace doa4::water_reflection_edge

REX_HOOK_RAW(sub_827160F8) {
  // Clear any prior stage's matched reflection texture pointer before initializing a new water stage.
  g_last_replaced_xpr_tex.store(0u, std::memory_order_release);
  const uint32_t prev_vs = rex::memory::load_and_swap<uint32_t>(
      rex::memory::GuestPtr(base, wre::kWaterVsSlotAddr));
  const uint32_t prev_ps = rex::memory::load_and_swap<uint32_t>(
      rex::memory::GuestPtr(base, wre::kWaterPsSlotAddr));
  __imp__sub_827160F8(ctx, base);
  InstallProjectiveWaterShadersIfNeeded(ctx, base, prev_vs == 0u && prev_ps == 0u);
  EnsureHiResWaterReflectionTargets(ctx, base);
}

REX_HOOK_RAW(sub_826C64B0) {
  wre::ScopedHiResWaterReflectionPass hires_guard(base);
  __imp__sub_826C64B0(ctx, base);
}

REX_HOOK_RAW(sub_826C6960) {
  wre::ScopedHiResWaterReflectionPass hires_guard(base);
  __imp__sub_826C6960(ctx, base);
}

REX_HOOK_RAW(sub_82474658) {
  const uint32_t hires_tex = g_hires_refl_tex.load(std::memory_order_acquire);
  if (wre::ShouldRedirectWaterResolveTarget(t_hires_resolve_active, ctx.r3.u32, ctx.r4.u32,
                                            hires_tex)) {
    g_last_replaced_xpr_tex.store(ctx.r4.u32, std::memory_order_release);
    ctx.r4.u64 = hires_tex;
  }
  auto* const drv = doa4::native_render::ActiveNativeDriver();
  uint16_t refl_scale = 100u;
  if (drv != nullptr && drv->HasSurface() && !drv->IsGpuDiscardActive() &&
      !rex::savestate::IsGpuDiscardActive()) {
    const auto opts = doa4::native_render::CaptureGetLowSpecOptions();
    refl_scale = static_cast<uint16_t>(
        doa4::native_render::ResolveNativeReflectionScalePct(opts.reflections_mode));
  }
  doa4::native_render::ScopedOffscreenScalePct scale_guard(refl_scale != 100u, refl_scale);
  __imp__sub_82474658(ctx, base);
}

REX_HOOK_RAW(sub_827179D0) {
  // Capture r3 before __imp__sub_827179D0 runs (the guest callee clobbers volatile r3..r12).
  const uint32_t water_addr = ctx.r3.u32;

  const uint32_t hires_tex = g_hires_refl_tex.load(std::memory_order_acquire);
  if (wre::ShouldRedirectWaterBindTexture(
          ctx.r5.u32, g_last_replaced_xpr_tex.load(std::memory_order_acquire), hires_tex)) {
    ctx.r5.u64 = hires_tex;
  }

  __imp__sub_827179D0(ctx, base);

  const uint32_t water_ready =
      water_addr != 0u
          ? rex::memory::load_and_swap<uint32_t>(rex::memory::GuestPtr(base, water_addr + wre::kWaterReadyOffset))
          : 0u;
  const uint32_t device_addr = rex::memory::load_and_swap<uint32_t>(
      rex::memory::GuestPtr(base, wre::kStateWrapperAddr + wre::kWrapperDeviceOffset));

  if (!wre::ShouldOverrideReflectionAddress(water_addr, water_ready, device_addr)) {
    return;
  }

  bool applied = false;
  {
    ScopedPpcContextRestore restore(ctx);
    uint8_t* const recording_ptr =
        rex::memory::GuestPtr(base, wre::kStateWrapperAddr + wre::kWrapperRecordingOffset);

    applied = wre::ApplyReflectionMirrorOverride(
        water_addr, water_ready, device_addr, recording_ptr,
        [&](uint32_t stage, uint32_t state_offset, uint32_t value) {
          ctx.r3.u64 = wre::kStateWrapperAddr;
          ctx.r4.u64 = stage;
          ctx.r5.u64 = state_offset;
          ctx.r6.u64 = value;
          __imp__sub_827662C0(ctx, base);
        },
        []([[maybe_unused]] uint8_t* p, [[maybe_unused]] std::size_t n) { DOA4_RB_ANNOUNCE(p, n); });
  }

  if (applied && !g_logged_override.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO("[doa4][WATER] switched planar reflection sampler 0xb AddressU/V from CLAMP to MIRROR");
  }
}
