// DOA4 native SDL_GPU graphics driver (Phase 1C 2D/3D backend + ImGui overlay backend).
#pragma once

#include <array>
#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#include <rex/gpu/graphics_driver.h>
#include <rex/guest.h>
#include <rex/pace_stats.h>
#include <rex/result.h>
#include <rex/setting.h>
#include <rex/settings_registry.h>
#include <rex/types.h>
#include <rex/utility.h>

#include "render/doa4_native_2d.h"
#include "render/doa4_native_3d.h"
#include "render/doa4_native_backend.h"
#include "render/doa4_native_capture.h"
#include "render/doa4_native_shader_cache.h"
#include "render/doa4_native_sync.h"

struct ImGuiContext;
struct SDL_GPUCommandBuffer;
struct SDL_GPUDevice;
struct SDL_GPUFence;
struct SDL_GPUTexture;
struct SDL_Window;

namespace doa4::native_render {

class Doa4NativeGraphicsDriver final : public rex::gpu::IGraphicsDriver {
 public:
  Doa4NativeGraphicsDriver() = default;
  ~Doa4NativeGraphicsDriver() override;

  Doa4NativeGraphicsDriver(const Doa4NativeGraphicsDriver&) = delete;
  Doa4NativeGraphicsDriver& operator=(const Doa4NativeGraphicsDriver&) = delete;

  // rex::IDriver
  std::string_view GetName() const override;
  [[nodiscard]] rex::Result<void> Initialize(rex::IDriverContext& context) override;
  void Shutdown() override;

  // rex::gpu::IGraphicsDriver
  rex::gpu::IXenosGraphicsDriver* AsXenos() override { return nullptr; }
  bool RequiresMainThreadPresent() const override { return true; }
  [[nodiscard]] rex::Result<void> SetSurface(const rex::NativeWindow& window) override;
  bool HasSurface() const noexcept { return has_surface_.load(std::memory_order_acquire); }
  std::string ActiveAdapterName() const;
  std::string ActiveDriverName() const;
  std::string ActiveBackendName() const;
  [[nodiscard]] rex::Result<void> AttachTitle(const rex::TitleInfo& info,
                                              rex::IPhysicalMemory& memory,
                                              rex::IPhysicalWriteWatch& watch,
                                              rex::IGuestInterrupts& interrupts) override;
  void DetachTitle() override;
  rex::gpu::FrameStatus WaitForFrame(rex::u32 timeout_ms) override;
  void ResizeSurface(rex::u32 width, rex::u32 height) override;
  [[nodiscard]] bool BeginPresent() override;
  void RenderOverlays(ImDrawData& draw_data) override;
  void EndPresent() override;
  void OnGuestSwap(bool gpu_discard_active, bool swap_already_recorded = false);
  void WakeUiLoop() noexcept;
  rex::IPhysicalMemory* PhysicalMemory() const noexcept;
  void WatchPhysicalRange(uint32_t phys_addr, uint32_t length, bool allow_soft_watch = true);
  void EndSoftWatchFrame(bool advance_age = true);
  PhysicalDirtyPageTracker& WriteTracker() noexcept { return write_tracker_; }

  // Thread-safe guest shader registration and eviction handoff.
  void RegisterGuestShader(uint32_t handle, ParsedGuestShader shader);
  void EvictGuestShader(uint32_t handle);

  // Thread-safe backend->capture cache cap eviction feedback.
  uint64_t EvictedFeedbackGen() const noexcept;
  bool DrainEvictedFeedback(uint64_t& io_last_gen,
                            std::vector<uint64_t>& out_tex_keys,
                            std::vector<uint64_t>& out_vb_keys,
                            std::vector<uint64_t>& out_ib_keys);

  // Phase 1C bundled 2D+3D frame submission + recycled warm bundle pool + mid-frame chunks.
  NativeFrameBundle AcquireRecycledBundle();
  void RecycleBundle(NativeFrameBundle&& bundle);
  bool IsMidFrameChunkStreamingEnabled() const noexcept {
    return chunk_streaming_enabled_.load(std::memory_order_acquire);
  }
  bool CanStreamMidFrameChunk();
  bool SubmitNativeChunk(NativeFrameBundle&& bundle,
                         std::vector<TextureUploadCmd>&& tex_uploads,
                         std::vector<BufferUploadCmd>&& buf_uploads,
                         std::vector<EvictResourceCmd>&& pre_evictions);
  bool SubmitNativeFrame(NativeFrameBundle&& bundle,
                         std::vector<TextureUploadCmd>&& tex_uploads,
                         std::vector<BufferUploadCmd>&& buf_uploads,
                         std::vector<EvictResourceCmd>&& evictions,
                         bool gpu_discard_active);
  // Phase 1B backwards-compatible forwarding overload (Pre-flight Ruling #3).
  bool SubmitNativeFrame(NativeFrameCommands&& frame,
                         std::vector<TextureUploadCmd>&& uploads,
                         bool gpu_discard_active);

  // Title-control / telemetry overrides
  void SetUnlockedFrameRate(int32_t rate);
  int32_t GetUnlockedFrameRate() const noexcept;
  void SetFrameDelayMs(int32_t ms) noexcept;
  int32_t GetFrameDelayMs() const noexcept;
  void AdjustSwapPacerPhaseNs(int64_t delta_ns) noexcept;
  void SetPostEffect(NativePostEffect effect) noexcept;
  NativePostEffect GetPostEffect() const noexcept;
  void SetXboxGammaEnabled(bool enabled) noexcept;
  bool GetXboxGammaEnabled() const noexcept;
  void SetRenderAspect(NativeAspect aspect) noexcept;
  NativeAspect GetRenderAspect() const noexcept;
  void UpdateXboxGammaRamp(const uint8_t* ramp_be, size_t byte_len);
  rex::u64 GetSwapCount() const override;
  rex::u32 GetLastGuestSwap(rex::i64* qpc_out) const override;
  void SetLagMarksEnabled(bool enabled) noexcept;
  bool IsLagMarksEnabled() const noexcept;
  uint32_t DrainLagMarks(rex::pace_stats::LagPresentMark* out, uint32_t max_count);
  uint64_t LagMarksDropped() const noexcept;
  rex::savestate::GpuDrain DrainGpu(rex::u32 timeout_ms) override;
  void BeginGpuDiscard() override;
  void EndGpuDiscard() override;
  void ResetGpuDiscard() override;
  bool IsGpuDiscardActive() const noexcept;
  rex::savestate::GpuDiscardStats GetGpuDiscardStats() const override;
  bool CaptureGuestOutput(rex::gpu::CapturedFrame& out) override;
  bool ReadbackRtAliasToRgba8(uint32_t tex_addr,
                              uint32_t target_w,
                              uint32_t target_h,
                              std::vector<uint8_t>& out_rgba8);
  bool ReadbackRtAliasR32FBatch(std::span<const uint32_t> tex_addrs,
                                std::vector<float>& out_values);
  bool ReadbackDepthSampleR32F(uint32_t depth_tex_addr, float u, float v, float& out_depth);
  bool GetGpuTimingStats(rex::pace_stats::GpuTimingStats* out) const override;

 private:
  class WriteWatchListener final : public rex::IPhysicalWriteListener {
   public:
    WriteWatchListener(PhysicalDirtyPageTracker* tracker,
                       std::atomic<uint64_t>* write_faults,
                       std::atomic<uint64_t>* write_faults_total) noexcept
        : tracker_(tracker),
          write_faults_(write_faults),
          write_faults_total_(write_faults_total) {}
    rex::PhysicalRange OnPhysicalWrite(rex::PhysicalRange range, bool exact) override {
      if (write_faults_total_ != nullptr) {
        write_faults_total_->fetch_add(1u, std::memory_order_relaxed);
      }
      if (tracker_ == nullptr) {
        return rex::PhysicalRange{0u, 0xFFFFFFFFu};
      }
      uint32_t u_addr = 0u;
      uint32_t u_len = 0xFFFFFFFFu;
      const bool hit =
          tracker_->RecordWriteAndUnwatch(range.address, range.length, exact, u_addr, u_len);
      if (hit && write_faults_ != nullptr) {
        write_faults_->fetch_add(1u, std::memory_order_relaxed);
      }
      return rex::PhysicalRange{u_addr, u_len};
    }

   private:
    PhysicalDirtyPageTracker* tracker_ = nullptr;
    std::atomic<uint64_t>* write_faults_ = nullptr;
    std::atomic<uint64_t>* write_faults_total_ = nullptr;
  };

  class NativeCompatSettings final : public rex::SettingOwner {
   public:
    NativeCompatSettings() : rex::SettingOwner("gpu.xenos") {}
    REX_SETTING(bool, present_letterbox, true, "Keep the title's aspect ratio when presenting");
    REX_SETTING(std::string, swap_post_effect, "none", "Swap post effect",
                rex::Allowed("none", "fxaa", "fxaa_extreme"));
    // Netplay hand-off compatibility settings matching XenosSettings defaults and validators so
    // mixed doa4_native <-> Xenos sessions capture and apply identical guest settings.
    REX_SETTING(std::string, readback_resolve, "none",
                "Controls CPU readback of render to texture resolve results",
                rex::Allowed("none", "fast", "some", "full"));
    REX_SETTING(bool, readback_resolve_half_pixel_offset, false,
                "When draw resolution scaling is active, sample from the center of each scaled "
                "block during resolve readback downscale");
    REX_SETTING(bool, readback_memexport, true,
                "Enable CPU readback of shader memexport writes. Keeps guest memory coherent and "
                "adds GPU and CPU sync cost");
    REX_SETTING(bool, readback_memexport_fast, true,
                "Use fast double buffered memexport readback when possible, with automatic "
                "fallback to full synchronous readback");
    REX_SETTING(rex::i32, query_occlusion_fake_sample_count, 1000,
                "Fake sample count for occlusion queries", rex::Range{1, 100000});
    REX_SETTING(bool, occlusion_query_enable, true, "Enable host occlusion query handling");
    REX_SETTING(bool, clear_memory_page_state, true,
                "Refresh the page valid state from GPU written memory at frame end");
    REX_SETTING(bool, gpu_upload_prefetch, false,
                "Batch-upload at frame end the guest memory pages draws read two frames ago that "
                "are currently invalid");
    REX_SETTING(bool, gpu_submit_snapshot, false,
                "Draw animated models from a copy of their vertex data taken at the guest's swap");
    REX_SETTING(bool, async_shader_compilation, true,
                "Compile shaders and create pipelines asynchronously in background threads");
  };

#if defined(_WIN32)
  class NativeBackendCompatSettings final : public rex::SettingOwner {
   public:
    NativeBackendCompatSettings() : rex::SettingOwner("gpu.d3d12") {}
    REX_SETTING(bool, readback_resolve, false, "Read render to texture results on the CPU");
    REX_SETTING(bool, readback_memexport, false,
                "Read data written by memory export in shaders on the CPU");
  };
#else
  class NativeBackendCompatSettings final : public rex::SettingOwner {
   public:
    NativeBackendCompatSettings() : rex::SettingOwner("gpu.vulkan") {}
    REX_SETTING(bool, readback_resolve, false, "Read render to texture results on the CPU");
    REX_SETTING(bool, readback_memexport, false,
                "Read data written by memory export in shaders on the CPU");
  };
#endif

  struct PendingCapture {
    enum class Kind : uint8_t {
      kPresentOutput = 0,
      kRtAliasRgba8,
      kRtAliasR32FBatch,
      kDepthSampleR32F,
    };
    Kind kind = Kind::kPresentOutput;
    uint32_t tex_addr = 0u;
    uint32_t target_w = 0u;
    uint32_t target_h = 0u;
    std::vector<uint32_t> batch_tex_addrs;
    float sample_u = 0.0f;
    float sample_v = 0.0f;
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<uint8_t> data;
    std::vector<float> floats;
    float depth = 1.0f;
    bool done = false;
    bool ok = false;
  };

  class NativeSubtickPacer {
   public:
    static constexpr uint32_t kWatchReal = 0u;
    static constexpr uint32_t kWatchPred = 1u;
    static constexpr uint32_t kWatchSlotCount = 2u;

    explicit NativeSubtickPacer(Doa4NativeGraphicsDriver* owner) noexcept : owner_(owner) {}
    ~NativeSubtickPacer() {
      Stop();
      DestroyWin32WaitHandles();
    }

    NativeSubtickPacer(const NativeSubtickPacer&) = delete;
    NativeSubtickPacer& operator=(const NativeSubtickPacer&) = delete;

    void Arm(int64_t target_ns);
    void Disarm() noexcept;
    void WatchFence(uint32_t slot,
                    SDL_GPUDevice* device,
                    bool signaled_polarity,
                    SDL_GPUFence* fence,
                    uint64_t watch_id);
    void ClearWatchFence(SDL_GPUFence* fence) noexcept;
    bool TakeWatchDoneNs(uint32_t slot, uint64_t watch_id, int64_t& out_done_ns) noexcept;
    void Stop() noexcept;
    void ResetForStart() noexcept;

   private:
    struct WatchSlot {
      SDL_GPUDevice* device = nullptr;
      bool polarity = true;
      SDL_GPUFence* fence = nullptr;
      uint64_t id = 0u;
      bool done = false;
      int64_t done_ns = 0;
    };

    bool AnyWatchActiveLocked() const noexcept {
      for (const WatchSlot& w : watches_) {
        if (w.fence != nullptr) {
          return true;
        }
      }
      return false;
    }
    void SignalWakeLocked(bool broadcast = false) noexcept;
    void EnsureWin32WaitHandlesLocked() noexcept;
    void DestroyWin32WaitHandles() noexcept;
    void RunLoop();

    Doa4NativeGraphicsDriver* owner_ = nullptr;
    std::mutex mutex_;
    std::condition_variable cv_;
    std::thread thread_;
    bool stopping_ = false;
    bool armed_ = false;
    int64_t target_ns_ = 0;
    std::array<WatchSlot, kWatchSlotCount> watches_{};
#if defined(_WIN32)
    void* win_wake_event_ = nullptr;
    void* win_hr_timer_ = nullptr;
#endif
  };

  bool DispatchCaptureRequest(const std::shared_ptr<PendingCapture>& req);
  void ExecuteDrainedFramesOnUiThread(std::vector<PendingNativeFrame>& local_frames,
                                      bool allow_prediction_capture = false);
  void ExecutePendingFramesOnUiThread(bool allow_prediction_capture = false);
  void ExecutePartialChunksOnUiThread(std::vector<PendingNativeFrame>& local_chunks);
  void DrainOrphanEvictionsOnUiThread();
  void ServicePendingCaptureOnUiThread();
  void BindOrRefreshAnisoOverride();
  void BindOrRefreshPresentVsync();
  void BindOrRefreshVblankRate();
  void ApplyPresentModeOnUiThread(bool present_vsync);
  void ApplyUnlockedRateChangeOnUiThread(int32_t want_rate, bool want_present_vsync);
  void ApplyPendingRenderExtentOnUiThread();
  void RefreshDisplayHzOnUiThread() noexcept;
  void FlushDeferredPostEvictionsOnUiThread();
  void CaptureActiveBundleFromFrame(NativeFrameBundle&& bundle);
  void ReleaseActiveBundleToPool();
  void ClearPredictedSchedule(bool record_pacing) noexcept;
  void AdvanceOrFinalizePredictedSlotAfterSkip() noexcept;
  void StandDownAndFlushPredictionOnUiThread();
  void RetireCompletedFence(SDL_GPUFence*& fence);
  void DeferOrRetireFence(SDL_GPUFence*& fence);
  void FlushRetiredFencesOnUiThread() noexcept;
  void DrainAndReleaseAllFencesOnUiThread(bool gpu_already_idle = false) noexcept;
  void PollGpuFencesNonBlocking(int64_t now_ns);
  void HandlePendingRollbackOnUiThread();
  bool TryBeginPredictedPresent();
  void PreparePredictionAfterRealPresent(int64_t real_submit_ns);
  void ResetUnlockedStateOnUiThread() noexcept;
  uint32_t RecordGuestSwap() noexcept;
  void ReleaseSurfaceResources();

  SDL_GPUDevice* device_ = nullptr;
  ShaderFormatKind shader_format_ = ShaderFormatKind::kDxbc;
  NativePresentMode active_present_mode_ = NativePresentMode::kVsync;
  uint32_t allowed_frames_in_flight_ = 2u;
  bool applied_present_vsync_ = false;
  SDL_Window* window_ = nullptr;
  SDL_GPUCommandBuffer* cmd_ = nullptr;
  SDL_GPUTexture* swapchain_tex_ = nullptr;
  rex::u32 swap_w_ = 0;
  rex::u32 swap_h_ = 0;
  rex::u32 surface_w_ = 0;
  rex::u32 surface_h_ = 0;

  ImGuiContext* imgui_ctx_ = nullptr;
  bool imgui_initialized_ = false;
  bool logged_backend_ = false;
  struct OverlayTextureInfo {
    int width = 0;
    int height = 0;
  };
  std::unordered_map<SDL_GPUTexture*, OverlayTextureInfo> overlay_textures_;
  std::vector<SDL_GPUTexture*> overlay_tex_snapshot_;

  std::atomic<bool> has_surface_{false};
  std::atomic<bool> frame_ready_{false};
  std::atomic<uint32_t> ui_wakeup_event_{0u};
  std::atomic<bool> ui_wakeup_active_{false};
  std::atomic<uint8_t> post_effect_{static_cast<uint8_t>(NativePostEffect::kNone)};
  std::atomic<bool> xbox_gamma_enabled_{false};
  std::atomic<bool> present_dirty_{false};
  std::atomic<bool> gpu_discard_active_{false};
  std::atomic<rex::u64> gpu_discard_frames_{0};
  std::atomic<rex::u64> gpu_discard_draws_{0};
  std::atomic<rex::u64> gpu_discard_waits_{0};
  std::atomic<rex::u64> swap_count_{0};
  std::atomic<rex::u64> present_count_{0};
  std::atomic<rex::i64> last_swap_qpc_{0};
  std::atomic<rex::u32> last_swap_ordinal_{0};
  uint32_t last_executed_swap_ordinal_ = 0u;  // UI-thread only
  uint32_t present_swap_ordinal_ = 0u;        // UI-thread only (BeginPresent..EndPresent)
  int64_t last_executed_guest_wake_ns_ = 0;   // UI-thread only
  int64_t present_guest_wake_ns_ = 0;         // UI-thread only (BeginPresent..EndPresent)
  uint64_t diag_focused_presents_ = 0u;
  uint64_t diag_unfocused_presents_ = 0u;
  uint64_t diag_skip_occluded_ = 0u;
  uint64_t diag_acquire_fails_ = 0u;
  uint64_t diag_wake_us_sum_ = 0u;
  uint64_t diag_wake_samples_ = 0u;
  uint64_t diag_wake_gt5ms_ = 0u;
  uint64_t diag_acquire_us_sum_ = 0u;
  uint64_t diag_acquire_gt5ms_ = 0u;
  uint64_t diag_submit_us_sum_ = 0u;
  uint64_t diag_submit_samples_ = 0u;
  uint64_t diag_submit_gt5ms_ = 0u;
  uint64_t diag_midframe_chunks_exec_ = 0u;
  int64_t pending_chunk_work_us_ = 0;
  std::atomic<bool> chunk_streaming_enabled_{false};
  bool env_midframe_chunks_enabled_ = true;
  std::atomic<int32_t> frame_delay_ms_{-1};
  std::atomic<bool> vsync_active_for_delay_{false};
  std::atomic<int32_t> display_hz_x100_{6000};
  std::atomic<int64_t> refresh_period_ns_{NativeFrameDelayController::kDefaultPeriodNs};
  std::atomic<int64_t> last_vblank_anchor_ns_{0};
  std::atomic<int64_t> last_guest_wake_ns_{0};
  std::atomic<int64_t> last_frame_work_ns_{0};
  std::atomic<int64_t> last_applied_delay_ns_{0};
  std::atomic<bool> frame_delay_active_last_{false};
  std::atomic<bool> frame_delay_overrun_{false};
  std::atomic<int64_t> vblank_rate_x100_{FramePacer60Hz::kDefaultRateX100};
  std::atomic<int64_t> pending_swap_phase_adjust_ns_{0};
  std::atomic<uint64_t> diag_frame_delay_frames_{0u};
  std::atomic<uint64_t> diag_frame_delay_us_sum_{0u};
  int64_t present_acq_done_ns_ = 0;
  uint64_t present_acq_us_ = 0u;
  std::atomic<int64_t> last_swap_steady_ns_{0};
  std::atomic<bool> lag_marks_enabled_{false};
  mutable std::mutex lag_marks_mutex_;
  NativeLagMarkRing<rex::pace_stats::LagPresentMark, 1024u> lag_marks_{};
  std::atomic<bool> present_vsync_requested_{false};
  std::string present_mode_override_{};
  std::atomic<int32_t> unlocked_rate_requested_{60};
  int32_t applied_unlocked_rate_ = 60;  // UI-thread only
  double unlocked_damp_ = 1.0;
  float env_override_t_ = 0.0f;
  bool env_force_scene_on_ = false;
  float display_hz_ = 60.0f;  // UI-thread only
  std::atomic<uint64_t> rollback_epoch_{0u};
  uint64_t ui_seen_rollback_epoch_ = 0u;  // UI-thread only
  std::vector<EvictResourceCmd> deferred_post_evictions_;
  NativeCaptureSlot capture_slots_[3]{};
  std::vector<uint32_t> partners_[2]{};
  uint32_t partners_swap_[2] = {UINT32_MAX, UINT32_MAX};
  rex::gpu::unlocked::PairScratch pair_scratch_{};
  rex::gpu::unlocked::CameraScratch cam_scratch_{};
  std::vector<rex::gpu::unlocked::DrawConsts> view_cur_{};
  std::vector<rex::gpu::unlocked::DrawConsts> view_prev_{};
  NativeFrameBundle active_bundle_{};
  bool has_active_bundle_ = false;
  NativePredictedPlan active_plan_{};
  NativeStatefulRtScan active_rt_scan_{};
  NativePredConstPatch pred_const_patch_{};
  NativeBudgetGuard budget_guard_{};
  rex::gpu::unlocked::SceneSpan scene_span_{};
  uint64_t scene_prev_ = rex::gpu::unlocked::kSceneWordDefault;
  uint64_t pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
  bool has_pending_real_scene_word_ = false;
  uint32_t pred_swap_counter_ = 0u;
  uint32_t pred_cur_swap_ = 0u;
  bool pred_schedule_active_ = false;
  uint32_t pred_extra_count_ = 0u;
  uint32_t pred_next_slot_ = 0u;
  uint32_t pred_tick_presented_ = 0u;
  uint32_t pred_tick_missed_ = 0u;
  uint32_t pred_tick_busy_skips_ = 0u;
  int64_t pred_real_swap_ns_ = 0;
  int64_t pred_real_anchor_ns_ = 0;
  double pred_real_cpu_ms_ = 0.0;
  bool fence_signaled_polarity_ = true;  // Probed once per device in SetSurface()
  uint64_t next_fence_watch_id_ = 0u;
  SDL_GPUFence* real_fence_ = nullptr;
  uint64_t real_fence_watch_id_ = 0u;
  int64_t real_exec_submit_ns_ = 0;
  int64_t real_submit_ns_ = 0;
  bool real_fence_observed_ = false;
  SDL_GPUFence* pred_fence_ = nullptr;
  uint64_t pred_fence_watch_id_ = 0u;
  int64_t pred_exec_submit_ns_ = 0;
  int64_t pred_submit_ns_ = 0;
  bool pred_fence_observed_ = false;
  uint32_t pred_fence_extra_count_ = 1u;
  double pred_fence_cpu_ms_ = 0.0;
  bool pred_fence_allocated_scratch_ = false;
  uint32_t pred_pending_extra_count_ = 1u;
  double pred_pending_cpu_ms_ = 0.0;
  bool pred_pending_allocated_scratch_ = false;
  // Vendored SDL 3.4.14 D3D12/Metal non-swapchain SubmitAndAcquireFence fences have refcount=1
  // while their command buffer still sits in renderer->submittedCommandBuffers[]. Never call
  // SDL_ReleaseGPUFence until a subsequent swapchain SDL_SubmitGPUCommandBuffer (or WaitForGPUIdle)
  // has cleaned the completed command buffer after the fence was observed signaled.
  std::vector<SDL_GPUFence*> pending_release_fences_{};
  std::vector<SDL_GPUFence*> retired_fences_{};
  bool present_is_predicted_ = false;
  bool present_had_real_frame_ = false;
  bool present_track_real_fence_ = false;
  bool present_allow_prediction_ = false;
  bool last_present_was_predicted_ = false;
  uint64_t uf_fight_ticks_ = 0u;
  uint64_t uf_made_ = 0u;
  uint64_t uf_presented_ = 0u;
  uint64_t uf_late_ = 0u;
  uint64_t uf_late_real_submit_ = 0u;
  uint64_t uf_busy_skip_ = 0u;
  uint64_t uf_acq_skip_ = 0u;
  uint64_t uf_cut_ = 0u;
  uint64_t uf_nocam_ = 0u;
  uint64_t uf_noprev_ = 0u;
  uint64_t uf_vsync_sd_ = 0u;
  uint64_t uf_rb_cancels_ = 0u;
  uint64_t uf_prot_offscreen_max_ = 0u;
  uint64_t uf_prot_alias_max_ = 0u;
  NativeSubtickPacer pacer_{this};
  std::atomic<rex::u64> detached_tex_failed_cap_{0};
  std::atomic<uint64_t> watch_arms_{0};
  std::atomic<uint64_t> soft_watch_hits_{0};
  std::atomic<uint64_t> write_faults_{0};
  std::atomic<uint64_t> write_faults_total_{0};
  std::atomic<uint64_t> backend_frames_executed_{0};
  NativeFrameTimingWindow timing_window_{};
  mutable std::mutex timing_stats_mutex_;
  NativeTimingWindowSnapshot timing_snapshot_{};
  std::mutex capture_telemetry_mutex_;
  CaptureTelemetry detached_capture_telemetry_{};

  std::mutex capture_caller_mutex_;
  std::mutex capture_mutex_;
  std::condition_variable capture_cv_;
  std::atomic<bool> capture_pending_{false};
  std::thread::id ui_thread_id_{};
  bool capture_device_ready_ = false;
  bool capture_shutdown_ = false;
  bool in_present_ = false;  // UI-thread-only flag set during BeginPresent..EndPresent.
  std::shared_ptr<PendingCapture> active_capture_;

  FramePacer60Hz swap_pacer_{};
  NativeFrameDelayController frame_delay_ctrl_{};
  Doa4NativeBackend backend_{};
  std::mutex bundle_pool_mutex_;
  NativeFrameBundlePool bundle_pool_{};
  std::mutex frame_mutex_;
  PendingNativeFrameQueue pending_queue_{};
  bool has_presented_once_ = false;
  bool was_window_active_ = false;
  bool force_present_ = true;
  std::atomic<uint8_t> requested_aspect_{0u};
  NativeAspectResizeTracker aspect_resize_{};
  int64_t last_present_ns_ = 0;
  std::atomic<rex::IPhysicalMemory*> physical_memory_{nullptr};
  std::mutex watch_range_mutex_;
  bool soft_watch_enabled_ = true;
  std::vector<rex::PhysicalRange> soft_ranges_scratch_{};
  std::vector<std::pair<uint32_t, uint32_t>> hard_promote_scratch_{};
  std::vector<rex::PhysicalRange> hard_promote_ranges_scratch_{};
  PhysicalDirtyPageTracker write_tracker_{};
  WriteWatchListener write_listener_{&write_tracker_, &write_faults_, &write_faults_total_};
  std::atomic<rex::IPhysicalWriteWatch*> write_watch_{nullptr};
  rex::ScopeGuard write_watch_guard_{};
  rex::IGuestInterrupts* guest_interrupts_ = nullptr;
  std::atomic<bool> vsync_running_{false};
  std::mutex cmd_thread_mutex_;
  std::condition_variable cmd_thread_cv_;
  rex::ScopeGuard cmd_thread_{};
  rex::ScopeGuard vsync_thread_{};
  NativeCompatSettings compat_settings_{};
  NativeBackendCompatSettings backend_compat_settings_{};
  rex::ISettingsRegistry* settings_registry_ = nullptr;
  rex::ScopeGuard post_effect_watch_{};
  rex::ScopeGuard aniso_watch_{};
  bool aniso_watch_bound_ = false;
  rex::ScopeGuard present_vsync_watch_{};
  bool present_vsync_watch_bound_ = false;
  rex::ScopeGuard vblank_rate_watch_{};
  bool vblank_rate_watch_bound_ = false;
  mutable std::mutex active_adapter_mutex_;
  std::string active_backend_name_;
  std::string active_adapter_name_;
  std::string active_driver_name_;
};

std::unique_ptr<rex::IDriver> CreateDoa4NativeDriver();
Doa4NativeGraphicsDriver* ActiveNativeDriver() noexcept;
void AdjustActiveSwapPacerPhaseNs(int64_t delta_ns) noexcept;

}  // namespace doa4::native_render
