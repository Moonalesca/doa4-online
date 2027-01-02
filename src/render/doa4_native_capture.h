// Guest 2D/3D/UI/video/clear/RT/DS/tiling/resolve/buffer/eviction capture for doa4_native.
#pragma once

#include <cstdint>

namespace doa4::native_render {

void CaptureBeginFrame(uint8_t* base);
void CaptureRegisterVertexShader(uint8_t* base, uint32_t blob_addr, uint32_t handle);
void CaptureRegisterPixelShader(uint8_t* base, uint32_t blob_addr, uint32_t handle);
void CaptureClearF(uint8_t* base,
                   uint32_t dev,
                   uint32_t flags,
                   uint32_t rect_addr,
                   uint32_t color_addr,
                   float clear_z,
                   uint32_t clear_stencil);
void CaptureSetRenderTargetSlot(uint8_t* base, uint32_t dev, uint32_t slot, uint32_t target_addr);
void CaptureSetDepthStencilTarget(uint8_t* base, uint32_t dev, uint32_t ds_addr);
void CaptureBeginFrameTilingBefore(uint8_t* base, uint32_t frame_target_addr);
void CaptureBeginFrameTilingAfter(uint8_t* base, uint32_t frame_target_addr);
void CaptureBeginTilingBefore(uint8_t* base,
                              uint32_t dev,
                              uint32_t clear_color_addr,
                              float clear_z,
                              uint32_t clear_stencil);
void CaptureBeginTilingAfter(uint8_t* base,
                             uint32_t dev,
                             uint32_t clear_color_addr,
                             float clear_z,
                             uint32_t clear_stencil);
void CaptureEndTilingBefore(uint8_t* base,
                            uint32_t dev,
                            uint32_t dest_tex_addr,
                            uint32_t clear_color_addr,
                            float clear_z,
                            uint32_t clear_stencil);
void CaptureEndTilingAfter(uint8_t* base, uint32_t dev);
void CaptureBeginVerticesBefore(uint8_t* base, uint32_t dev);
void CaptureBeginVerticesAfter(uint8_t* base,
                               uint32_t dev,
                               uint32_t prim_type,
                               uint32_t vertex_count,
                               uint32_t stride,
                               uint32_t vertex_ptr);
void CaptureDrawIndexedVerticesBefore(uint8_t* base, uint32_t dev);
void CaptureDrawIndexedVerticesAfter(uint8_t* base,
                                     uint32_t dev,
                                     uint32_t prim_type,
                                     uint32_t start_index,
                                     uint32_t index_count);
void CaptureDrawVerticesAutoIndexBefore(uint8_t* base, uint32_t dev);
void CaptureDrawVerticesAutoIndexAfter(uint8_t* base,
                                       uint32_t dev,
                                       uint32_t prim_type,
                                       uint32_t vertex_count);
void CaptureResolve(uint8_t* base,
                    uint32_t dev,
                    uint32_t flags,
                    uint32_t src_rect_addr,
                    uint32_t dest_tex_addr,
                    uint32_t dest_point_addr,
                    uint32_t clear_color_addr,
                    float clear_z,
                    uint32_t clear_stencil);
bool CaptureSetSuppressInternalClears(bool suppress);
struct CaptureLowSpecOptions {
  bool shadows = true;
  bool dof = true;
  bool bloom = true;
  int32_t fur_mode = 2;
  int32_t reflections_mode = 2;
  int32_t shadow_scale_pct = 100;
};
CaptureLowSpecOptions CaptureGetLowSpecOptions() noexcept;
void CapturePushSuppressDraws(bool suppress_resolves) noexcept;
void CapturePopSuppressDraws() noexcept;
void CapturePushOffscreenScalePct(uint16_t scale_pct) noexcept;
void CapturePopOffscreenScalePct() noexcept;
void CaptureBeginShadowPassSuppression(uint8_t* base);
void CaptureEndShadowPassSuppression() noexcept;
void CaptureBeginShadowPassScale(uint16_t scale_pct) noexcept;
void CaptureEndShadowPassScale() noexcept;
void CaptureBeginReflectionPass(uint8_t* base, bool suppress_draws, uint16_t scale_pct);
void CaptureEndReflectionPass() noexcept;
void CaptureSetFurShellFilter(bool active, int32_t fur_mode) noexcept;
void CaptureEnsurePostDofTargetPopulated(uint8_t* base);

struct ScopedOffscreenScalePct {
  explicit ScopedOffscreenScalePct(uint16_t scale_pct) noexcept : active_(scale_pct != 100u) {
    if (active_) {
      CapturePushOffscreenScalePct(scale_pct);
    }
  }
  ScopedOffscreenScalePct(bool enabled, uint16_t scale_pct) noexcept
      : active_(enabled && scale_pct != 100u) {
    if (active_) {
      CapturePushOffscreenScalePct(scale_pct);
    }
  }
  ~ScopedOffscreenScalePct() noexcept {
    if (active_) {
      CapturePopOffscreenScalePct();
    }
  }
  ScopedOffscreenScalePct(const ScopedOffscreenScalePct&) = delete;
  ScopedOffscreenScalePct& operator=(const ScopedOffscreenScalePct&) = delete;

 private:
  bool active_ = false;
};

struct ScopedCaptureSuppress {
  explicit ScopedCaptureSuppress(bool suppress_resolves) noexcept : active_(true) {
    CapturePushSuppressDraws(suppress_resolves);
  }
  ScopedCaptureSuppress(bool enabled, bool suppress_resolves) noexcept : active_(enabled) {
    if (active_) {
      CapturePushSuppressDraws(suppress_resolves);
    }
  }
  ~ScopedCaptureSuppress() noexcept {
    if (active_) {
      CapturePopSuppressDraws();
    }
  }
  ScopedCaptureSuppress(const ScopedCaptureSuppress&) = delete;
  ScopedCaptureSuppress& operator=(const ScopedCaptureSuppress&) = delete;

 private:
  bool active_ = false;
};

struct ScopedFurShellFilter {
  ScopedFurShellFilter(bool enabled, int32_t fur_mode) noexcept : active_(enabled) {
    if (active_) {
      CaptureSetFurShellFilter(true, fur_mode);
    }
  }
  ~ScopedFurShellFilter() noexcept {
    if (active_) {
      CaptureSetFurShellFilter(false, 2);
    }
  }
  ScopedFurShellFilter(const ScopedFurShellFilter&) = delete;
  ScopedFurShellFilter& operator=(const ScopedFurShellFilter&) = delete;

 private:
  bool active_ = false;
};

void CaptureTextureUnlock(uint8_t* base, uint32_t tex_addr);
void CaptureMemoryProtectChanged(uint8_t* base, uint32_t guest_va, uint32_t region_size);
void CaptureDestroyD3DResource(uint8_t* base, uint32_t res_addr);
void CapturePhotoSaveMenuReadback(uint8_t* base, uint32_t menu_va, uint32_t state);
void CapturePhotoAutofocusReadback(uint8_t* base);
void CapturePhotoFocusDepthReadback(uint8_t* base);
void CaptureSubmitSwap(uint8_t* base, bool gpu_discard_active, uint32_t front_buffer_addr = 0u);
struct CaptureTelemetry {
  static constexpr uint64_t kUntileSpikeThresholdUs = 8000u;

  uint64_t stream_vb_hits = 0u;
  uint64_t stream_vb_promotions = 0u;
  uint64_t stream_vb_demotions = 0u;
  uint64_t stream_vb_midframe_mutations = 0u;
  uint64_t max_stream_vb_midframe_mut_bytes = 0u;
  uint64_t max_dirty_vb_bytes = 0u;
  uint64_t dirty_vb_over_cap_count = 0u;
  uint64_t dirty_ib_count = 0u;
  uint64_t dirty_tex_count = 0u;
  uint64_t destroy_vb_evicts = 0u;
  uint64_t destroy_ib_evicts = 0u;
  uint64_t destroy_tex_evicts = 0u;
  uint64_t destroy_rt_evicts = 0u;
  uint64_t untile_us_total = 0u;
  uint64_t max_frame_untile_us = 0u;
  uint64_t untile_spikes_gt8ms = 0u;
  uint64_t max_frame_drain_us = 0u;
  uint64_t max_frame_tex_uploads = 0u;
  uint64_t const_pool_bytes_total = 0u;
  uint64_t inline_vb_bytes_total = 0u;
  uint64_t capture_frames = 0u;
  uint64_t page_cache_hits = 0u;
  uint64_t page_cache_misses = 0u;
  uint64_t page_cache_uncacheable = 0u;

  constexpr void CommitFrameSpikes(uint64_t frame_untile_us,
                                   uint64_t frame_drain_us,
                                   uint64_t frame_tex_uploads) noexcept {
    if (frame_untile_us > max_frame_untile_us) {
      max_frame_untile_us = frame_untile_us;
    }
    if (frame_untile_us >= kUntileSpikeThresholdUs) {
      untile_spikes_gt8ms += 1u;
    }
    if (frame_drain_us > max_frame_drain_us) {
      max_frame_drain_us = frame_drain_us;
    }
    if (frame_tex_uploads > max_frame_tex_uploads) {
      max_frame_tex_uploads = frame_tex_uploads;
    }
  }

  constexpr void Accumulate(const CaptureTelemetry& other) noexcept {
    stream_vb_hits += other.stream_vb_hits;
    stream_vb_promotions += other.stream_vb_promotions;
    stream_vb_demotions += other.stream_vb_demotions;
    stream_vb_midframe_mutations += other.stream_vb_midframe_mutations;
    if (other.max_stream_vb_midframe_mut_bytes > max_stream_vb_midframe_mut_bytes) {
      max_stream_vb_midframe_mut_bytes = other.max_stream_vb_midframe_mut_bytes;
    }
    if (other.max_dirty_vb_bytes > max_dirty_vb_bytes) {
      max_dirty_vb_bytes = other.max_dirty_vb_bytes;
    }
    dirty_vb_over_cap_count += other.dirty_vb_over_cap_count;
    dirty_ib_count += other.dirty_ib_count;
    dirty_tex_count += other.dirty_tex_count;
    destroy_vb_evicts += other.destroy_vb_evicts;
    destroy_ib_evicts += other.destroy_ib_evicts;
    destroy_tex_evicts += other.destroy_tex_evicts;
    destroy_rt_evicts += other.destroy_rt_evicts;
    untile_us_total += other.untile_us_total;
    if (other.max_frame_untile_us > max_frame_untile_us) {
      max_frame_untile_us = other.max_frame_untile_us;
    }
    untile_spikes_gt8ms += other.untile_spikes_gt8ms;
    if (other.max_frame_drain_us > max_frame_drain_us) {
      max_frame_drain_us = other.max_frame_drain_us;
    }
    if (other.max_frame_tex_uploads > max_frame_tex_uploads) {
      max_frame_tex_uploads = other.max_frame_tex_uploads;
    }
    const_pool_bytes_total += other.const_pool_bytes_total;
    inline_vb_bytes_total += other.inline_vb_bytes_total;
    capture_frames += other.capture_frames;
    page_cache_hits += other.page_cache_hits;
    page_cache_misses += other.page_cache_misses;
    page_cache_uncacheable += other.page_cache_uncacheable;
  }
};

void CaptureReset();
uint64_t CaptureProtectEpoch() noexcept;
void CaptureBumpProtectEpoch() noexcept;
uint64_t CaptureGetTexFailedCount() noexcept;
CaptureTelemetry CaptureGetTelemetry() noexcept;

}  // namespace doa4::native_render
