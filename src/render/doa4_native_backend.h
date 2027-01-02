// UI-thread SDL_GPU 2D/3D/video resource manager, command executor, and swapchain blit backend.
#pragma once

#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <memory>
#include <mutex>
#include <span>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "render/doa4_native_2d.h"
#include "render/doa4_native_3d.h"
#include "render/doa4_native_config.h"
#include "render/doa4_native_pso_manifest.h"
#include "render/doa4_native_shader_cache.h"
#include "render/doa4_native_unlocked.h"

struct SDL_GPUBuffer;
struct SDL_GPUColorTargetDescription;
struct SDL_GPUCommandBuffer;
struct SDL_GPUDevice;
struct SDL_GPUGraphicsPipeline;
struct SDL_GPUGraphicsPipelineCreateInfo;
struct SDL_GPUSampler;
struct SDL_GPUShader;
struct SDL_GPUTexture;
struct SDL_GPUTransferBuffer;

namespace doa4::native_render {

class Doa4NativeBackend {
 public:
  struct Stats {
    uint64_t frames_executed = 0;
    uint64_t draws_executed = 0;
    uint64_t yuv_draws_executed = 0;
    uint64_t draws_3d_executed = 0;
    uint64_t textures_uploaded = 0;
    uint64_t textures_unique = 0;
    uint64_t textures_failed = 0;
    uint64_t resolves_executed = 0;
    uint64_t depth_resolves_executed = 0;
    uint64_t rt_aliases = 0;
    uint64_t offscreen_rts = 0;
    uint64_t pipeline_count = 0;
    uint64_t shaders_tier2_compiled = 0;
    uint64_t shaders_tier2_cached = 0;
    uint64_t shaders_tier2_failed = 0;
    uint64_t vbs_cached = 0;
    uint64_t ibs_cached = 0;
    uint64_t evictions_executed = 0;
    uint64_t evictions_tex = 0;
    uint64_t evictions_vb = 0;
    uint64_t evictions_ib = 0;
    uint64_t evictions_rt = 0;
    uint64_t evictions_shader = 0;
    uint64_t exec_frames_timed = 0;
    uint64_t exec_cpu_us_total = 0;
    uint64_t blit_cpu_us_total = 0;
    uint64_t exec_max_us = 0;
    uint64_t exec_spikes_gt16ms = 0;
    uint64_t upload_us_total = 0;
    uint64_t pso_pre_us_total = 0;
    uint64_t max_frame_upload_us = 0;
    uint64_t max_frame_pso_pre_us = 0;
    uint64_t precompile_us = 0;
    uint64_t create_shader_us = 0;
    uint64_t create_pso_us = 0;
    uint64_t psos_created = 0;
    uint64_t worst_frame_upload_us = 0;
    uint64_t worst_frame_pso_pre_us = 0;
    uint64_t worst_frame_precompile_us = 0;
    uint64_t worst_frame_shader_us = 0;
    uint64_t worst_frame_pso_us = 0;
    NativeShaderCacheStats shader_cache{};
    uint64_t tex_pool_hits = 0;
    uint64_t rt_pool_hits = 0;
    uint64_t pushed_const_bytes = 0;
    uint64_t uncompacted_const_bytes = 0;
    uint64_t tier1_3d_hits = 0;
    uint64_t prewarmed_pso_hits = 0;
    uint64_t prewarmed_psos_built = 0;
    uint64_t parallel_pso_batches = 0;
    uint64_t parallel_psos_created = 0;
    uint64_t pred_frames_executed = 0;
    uint64_t pred_cpu_us_total = 0;
  };

  Doa4NativeBackend() = default;
  ~Doa4NativeBackend();

  Doa4NativeBackend(const Doa4NativeBackend&) = delete;
  Doa4NativeBackend& operator=(const Doa4NativeBackend&) = delete;

  bool Initialize(SDL_GPUDevice* device,
                  uint32_t render_w,
                  uint32_t render_h,
                  const std::filesystem::path& shader_cache_dir = {},
                  ShaderFormatKind shader_format = ShaderFormatKind::kDxbc,
                  bool supports_anisotropy = true);
  bool ResizeRenderExtent(uint32_t render_w, uint32_t render_h);
  uint32_t RenderWidth() const noexcept { return render_w_; }
  uint32_t RenderHeight() const noexcept { return render_h_; }
  void SetShaderCacheDir(const std::filesystem::path& shader_cache_dir);
  void SetAnisoOverride(int32_t aniso_override) noexcept;
  bool UpdateXboxGammaRamp(const uint8_t* ramp_be, size_t byte_len);
  void ResetXboxGammaLut() noexcept;
  void Shutdown();
  bool HasExecutedFrame() const noexcept;
  uint64_t FramesExecuted() const noexcept { return stats_.frames_executed; }

  // Thread-safe guest-to-UI shader registration and eviction handoff.
  void RegisterGuestShader(uint32_t handle, ParsedGuestShader shader);
  void EvictGuestShader(uint32_t handle);
  void ClearGuestShaders();

  // Thread-safe backend->capture cache cap eviction feedback.
  uint64_t EvictedFeedbackGen() const noexcept;
  bool DrainEvictedFeedback(uint64_t& io_last_gen,
                            std::vector<uint64_t>& out_tex_keys,
                            std::vector<uint64_t>& out_vb_keys,
                            std::vector<uint64_t>& out_ib_keys);

  // UI-thread read-only lookup into the active shader caches (zero allocations/compiles).
  void QueryDrawPredictionMeta(
      const Draw3DCmd& draw,
      uint64_t& out_vs_key,
      uint64_t& out_ps_key,
      uint32_t& out_used_mask,
      std::array<uint16_t, rex::gpu::unlocked::kPredRegCount>* out_pred_slots =
          nullptr) const noexcept;

  // On D3D12, may submit and replace `cmd` mid-frame to stay below SDL3's descriptor heap limits;
  // callers must pass a non-swapchain command buffer (before acquiring any swapchain texture on
  // it) and submit or reuse `cmd` if non-null on return.
  // When `is_partial_chunk` is true, records an in-progress mid-frame chunk (deferring
  // frames_executed, EnforceCacheCaps, and present_alias_addr_ until the final chunk).
  void ExecuteFrame(SDL_GPUCommandBuffer*& cmd,
                    const NativeFrameBundle& bundle,
                    std::vector<TextureUploadCmd>& tex_uploads,
                    std::vector<BufferUploadCmd>& buf_uploads,
                    std::vector<EvictResourceCmd>& prior_evictions,
                    std::vector<EvictResourceCmd>& post_evictions,
                    bool defer_post_evictions = false,
                    std::vector<EvictResourceCmd>* deferred_evictions_out = nullptr,
                    bool is_partial_chunk = false);
  void ExecutePredictedFrame(SDL_GPUCommandBuffer*& cmd,
                             const NativeFrameBundle& bundle,
                             const NativePredConstPatch& patch,
                             const NativeStatefulRtScan& rt_scan,
                             bool* out_allocated_scratch = nullptr);
  void ClearPredictedPresentOverride() noexcept;
  void ReleasePredictedScratchRts();
  void ExecuteEvictionsOnly(std::vector<EvictResourceCmd>& evictions);
  void TrimIdlePools();
  bool BlitToSwapchain(SDL_GPUCommandBuffer* cmd,
                       SDL_GPUTexture* swapchain,
                       uint32_t swap_w,
                       uint32_t swap_h,
                       int32_t swap_fmt,
                       bool letterbox,
                       NativePostEffect post_effect = NativePostEffect::kNone,
                       bool xbox_gamma = false);
  // Reads back the current present output texture on the UI/present thread as tightly packed
  // R8G8B8X8 pixels (alpha forced to 0xFF). Leaves outputs unchanged on failure.
  bool CapturePresentOutput(uint32_t& out_w,
                            uint32_t& out_h,
                            std::vector<uint8_t>& out_rgbx,
                            NativePostEffect post_effect = NativePostEffect::kNone,
                            bool xbox_gamma = false);
  // Reads back a resolved RT alias on the UI thread into tightly packed RGBA8 at (target_w,
  // target_h), blitting/resizing/converting as needed. Leaves `out_rgba8` untouched on failure.
  bool ReadbackRtAliasRgba8(uint32_t tex_addr,
                            uint32_t target_w,
                            uint32_t target_h,
                            std::vector<uint8_t>& out_rgba8);
  // Downloads 1x1 R32_FLOAT texels from a batch of resolved RT aliases in a single GPU command
  // buffer and fence wait. Returns false if no valid R32_FLOAT aliases exist in the batch.
  bool ReadbackRtAliasR32FBatch(std::span<const uint32_t> tex_addrs,
                                std::vector<float>& out_values);
  // Downloads a single R32_FLOAT depth sample at normalized (u, v) from a resolved depth alias.
  bool ReadbackDepthSampleR32F(uint32_t depth_tex_addr, float u, float v, float& out_depth);
  Stats GetStats() const noexcept;

 private:
  struct PresentSource {
    SDL_GPUTexture* texture = nullptr;
    uint32_t width = 0;
    uint32_t height = 0;
    int32_t format = 0;  // SDL_GPUTextureFormat
  };

  struct CachedTexture {
    SDL_GPUTexture* texture = nullptr;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t depth_or_layers = 1;
    uint32_t num_levels = 1;
    int32_t format = 0;  // SDL_GPUTextureFormat
    NativeTextureDimension dimension = NativeTextureDimension::k2D;
    uint32_t phys_addr = 0;
    uint32_t mip_phys_addr = 0;
    uint64_t approx_bytes = 0;
    uint64_t last_used_frame = 0;
    uint32_t usage = 0;
    bool needs_init_clear = false;
  };

  struct CachedBuffer {
    SDL_GPUBuffer* buffer = nullptr;
    uint32_t offset = 0;
    uint32_t size = 0;
    uint32_t phys_addr = 0;
    uint64_t last_used_frame = 0;
    BufferArenaAlloc alloc{};
  };

  struct GuestShaderEntry {
    std::shared_ptr<const ParsedGuestShader> parsed;
    uint64_t generation = 0;
  };

  struct BatchLatch {
    std::atomic<size_t> remaining{0};
    std::mutex mutex;
    std::condition_variable cv;

    void SignalOne() noexcept {
      if (remaining.fetch_sub(1u, std::memory_order_acq_rel) == 1u) {
        std::lock_guard<std::mutex> lock(mutex);
        cv.notify_all();
      }
    }
  };

  struct InFlightPsoEntry {
    std::mutex m;
    std::condition_variable cv;
    bool done = false;
  };

  struct PrewarmJob {
    std::shared_ptr<const ParsedGuestShader> parsed;
    bool has_decl = false;
    bool is_warmup = false;
    bool is_pso_prewarm = false;
    bool is_pso_batch = false;
    bool is_manifest_flush = false;
    Tier2PipelineContentKey pso_key{};
    SDL_GPUShader* batch_vs = nullptr;
    SDL_GPUShader* batch_ps = nullptr;
    SDL_GPUGraphicsPipeline** out_pipeline = nullptr;
    GuestVertexDeclKey decl{};
    bool force_positional_interp = false;
    bool filter_vs_to_ps_semantics = false;
    bool enable_alpha_test = false;
    std::vector<uint8_t> ps_required_sems;
    std::shared_ptr<BatchLatch> latch;
    uint8_t* out_ok = nullptr;
  };

  struct PipelineKey {
    NativeShaderKind shader_kind = NativeShaderKind::kUnknown;
    NativeBlendKey blend_key{};
    int32_t format = 0;  // SDL_GPUTextureFormat
    bool operator==(const PipelineKey&) const noexcept = default;
  };

  struct HelperPipelineKey {
    uint8_t kind = 0;  // 0 = clear_rect, 1 = depth_resolve
    bool has_color = false;
    int32_t color_fmt = 0;
    bool has_depth = false;
    uint8_t color_write_mask = 0x0Fu;
    bool clear_depth = false;
    bool clear_stencil = false;
    bool operator==(const HelperPipelineKey&) const noexcept = default;
  };

  using Tier2DepthStencilKey = ::doa4::native_render::Tier2DepthStencilKey;
  using Tier2RasterizerKey = ::doa4::native_render::Tier2RasterizerKey;

  struct Tier2PipelineKey {
    uint64_t vs_shader_id = 0u;
    uint64_t ps_shader_id = 0u;  // 0 = ps_dummy_depth_
    int32_t color_fmt = 0;
    bool has_color = false;
    int32_t depth_fmt = 0;
    bool has_depth = false;
    NativeBlendKey blend_key{};
    Tier2DepthStencilKey ds_key{};
    Tier2RasterizerKey rast_key{};
    NativePrimTopology topology = NativePrimTopology::kTriangleList;
    uint8_t slope_bias_scale = 1u;
    bool operator==(const Tier2PipelineKey&) const noexcept = default;
  };

  struct Tier2ShaderKey {
    uint32_t handle = 0u;
    uint64_t generation = 0u;
    uint64_t decl_hash = 0u;
    bool force_positional_interp = false;
    bool filter_vs_to_ps_semantics = false;
    bool enable_alpha_test = false;
    uint8_t ps_required_sems_count = 0u;
    std::array<uint8_t, 32u> ps_required_sems{};
    bool operator==(const Tier2ShaderKey&) const noexcept = default;
  };

  struct Tier2ShaderEntry {
    uint64_t shader_id = 0u;
    uint32_t handle = 0u;
    SDL_GPUShader* shader = nullptr;
    PipelineShaderSource content_source = PipelineShaderSource::kDiskCache;
    Sha256Digest content_key{};
    bool failed = false;
    uint32_t num_samplers = 0u;
    uint32_t num_storage_buffers = 0u;
    uint32_t const_vec4_count = 256u;
    uint32_t uncompacted_const_vec4_count = 256u;
    uint32_t pred_reg_used_mask = 0u;
    NativePredRegCfProgram pred_cf_program{};
    struct PredBoolMaskCacheSlot {
      uint32_t masked_bools[4]{};
      uint32_t used_mask = 0u;
      bool valid = false;
    };
    mutable PredBoolMaskCacheSlot pred_bool_cache[8]{};
    mutable uint8_t pred_bool_cache_next = 0u;
    std::vector<XenosConstSlotRange> const_ranges;
    uint64_t const_ranges_hash = 0u;
    std::array<uint16_t, rex::gpu::unlocked::kPredRegCount> pred_reg_packed_slots{};
    std::vector<XenosUsedSamplerBinding> samplers;
    std::vector<XenosUsedVfetchBinding> vfetch_buffers;
    std::vector<uint8_t> semantic_ids;  // Pre-sorted and deduplicated at creation time.
  };

  struct SamplerKeyHash {
    size_t operator()(const NativeSamplerKey& k) const noexcept;
  };
  struct PipelineKeyHash {
    size_t operator()(const PipelineKey& k) const noexcept;
  };
  struct HelperPipelineKeyHash {
    size_t operator()(const HelperPipelineKey& k) const noexcept;
  };
  struct Tier2PipelineKeyHash {
    size_t operator()(const Tier2PipelineKey& k) const noexcept;
  };
  struct Tier2ShaderKeyHash {
    size_t operator()(const Tier2ShaderKey& k) const noexcept;
  };
  struct ReadyDrawShaderKey {
    uint32_t vs_handle = 0u;
    uint32_t ps_handle = 0u;
    uint64_t decl_hash = 0u;
    bool enable_alpha_test = false;
    bool operator==(const ReadyDrawShaderKey&) const noexcept = default;
  };
  struct ReadyDrawShaderKeyHash {
    size_t operator()(const ReadyDrawShaderKey& k) const noexcept;
  };
  struct TexPoolKey {
    uint32_t width = 0u;
    uint32_t height = 0u;
    uint32_t depth_or_layers = 1u;
    uint32_t num_levels = 1u;
    int32_t format = 0;
    NativeTextureDimension dimension = NativeTextureDimension::k2D;
    bool operator==(const TexPoolKey&) const noexcept = default;
  };
  struct TexPoolKeyHash {
    size_t operator()(const TexPoolKey& k) const noexcept;
  };
  struct RtPoolKey {
    uint32_t width = 0u;
    uint32_t height = 0u;
    int32_t format = 0;
    uint32_t usage = 0u;
    bool operator==(const RtPoolKey&) const noexcept = default;
  };
  struct RtPoolKeyHash {
    size_t operator()(const RtPoolKey& k) const noexcept;
  };
  struct Sha256DigestHash {
    size_t operator()(const Sha256Digest& d) const noexcept {
      return static_cast<size_t>(d.Low64());
    }
  };

  SDL_GPUShader* CreateShaderFromBytecode(const struct ShaderBytecode& bc, bool is_vertex);
  PresentSource ResolvePresentSource() const noexcept;
  SDL_GPUShader* SelectFragmentShader(NativeShaderKind kind) const noexcept;
  SDL_GPUTexture* GetFallbackTextureForDim(uint8_t dim) const noexcept;
  SDL_GPUSampler* GetOrCreateSampler(const NativeSamplerKey& key, int32_t aniso_override = -1);
  SDL_GPUGraphicsPipeline* GetOrCreatePipeline(NativeShaderKind kind,
                                               const NativeBlendKey& blend_key,
                                               int32_t sdl_format);
  SDL_GPUGraphicsPipeline* GetOrCreateHelperPipeline(const HelperPipelineKey& key);
  SDL_GPUGraphicsPipeline* GetOrCreateFxaaPipeline(int32_t dst_fmt);
  bool RenderFxaaPass(SDL_GPUCommandBuffer* cmd,
                      SDL_GPUTexture* src_tex,
                      uint32_t src_w,
                      uint32_t src_h,
                      SDL_GPUTexture* dst_tex,
                      int32_t dst_fmt,
                      const PresentRect& dst_rect,
                      bool clear_dst,
                      NativePostEffect effect,
                      bool xbox_gamma = false,
                      bool* out_lut_uploaded = nullptr);
  bool UploadGammaLutIfDirty(SDL_GPUCommandBuffer* cmd, bool* out_uploaded = nullptr);
  Tier2PipelineKey BuildTier2PipelineKey(uint64_t vs_shader_id,
                                         uint64_t ps_shader_id,
                                         const Draw3DCmd& draw,
                                         const Tier2PipelineTargetInfo& target) const noexcept;
  void BuildTier2PipelineCreateInfo(const Tier2PipelineContentKey& ckey,
                                    SDL_GPUShader* vs,
                                    SDL_GPUShader* ps,
                                    SDL_GPUColorTargetDescription& out_color_desc,
                                    SDL_GPUGraphicsPipelineCreateInfo& out_info) const noexcept;
  Tier2PipelineContentKey BuildTier2PipelineContentKey(
      const Tier2PipelineKey& key,
      const Tier2ShaderEntry& vs_entry,
      const Tier2ShaderEntry* ps_entry) const noexcept;
  SDL_GPUGraphicsPipeline* GetOrCreateTier2Pipeline(const Tier2PipelineKey& key,
                                                    const Tier2ShaderEntry& vs_entry,
                                                    const Tier2ShaderEntry* ps_entry,
                                                    SDL_GPUShader* ps_gpu);
  SDL_GPUTexture* GetOrCreateRenderTarget(std::unordered_map<uint32_t, CachedTexture>& cache,
                                          uint32_t key,
                                          uint32_t width,
                                          uint32_t height,
                                          int32_t sdl_format,
                                          uint32_t usage,
                                          uint32_t* out_w,
                                          uint32_t* out_h,
                                          bool* out_newly_acquired = nullptr);
  const Tier2ShaderEntry* GetOrCompileTier2Shader(
      uint32_t handle,
      const GuestShaderEntry& entry,
      const GuestVertexDeclKey* decl,
      uint64_t decl_hash,
      bool force_positional_interp,
      bool filter_vs_to_ps_semantics,
      const std::vector<uint8_t>& ps_required_sems,
      bool enable_alpha_test = false);
  const Tier2ShaderEntry* GetOrCompileTier2VsForPs(const GuestShaderEntry& vs_guest,
                                                   uint32_t vs_handle,
                                                   const GuestVertexDeclKey* decl,
                                                   uint64_t decl_hash,
                                                   bool force_pos,
                                                   const Tier2ShaderEntry* ps_entry);

  bool EnsureTransferBuffer(SDL_GPUTransferBuffer** buf, uint32_t* cap, uint32_t needed_bytes);
  SDL_GPUTransferBuffer* SelectTransferBuffer(uint32_t needed_bytes,
                                              uint32_t steady_max_bytes,
                                              SDL_GPUTransferBuffer** steady_buf,
                                              uint32_t* steady_cap,
                                              SDL_GPUTransferBuffer** burst_buf,
                                              uint32_t* burst_cap);
  bool EnsureGpuBuffer(SDL_GPUBuffer** buf,
                       uint32_t* cap,
                       uint32_t usage,
                       uint32_t needed_bytes);
  bool EnsureVertexBuffers(uint32_t needed_bytes);
  bool EnsureInline3DBuffers(uint32_t vb_bytes, uint32_t ib_bytes);
  bool EnsureCaptureRgba8Texture(uint32_t width, uint32_t height);
  bool EnsureDownloadTransferBuffer(SDL_GPUTransferBuffer** buf,
                                    uint32_t* cap,
                                    uint32_t needed_bytes);
  void PrewarmUniformBufferPool();
  void RecycleTextureToPool(const CachedTexture& entry);
  void RecycleRtToPool(const CachedTexture& entry);

  void StartPrewarmWorkers();
  void StopPrewarmWorkers();
  void PrewarmWorkerLoop();
  void ExecutePrewarmJob(const PrewarmJob& job);
  SDL_GPUShader* MaterializePrewarmShader(PipelineShaderSource source,
                                          const Sha256Digest& key,
                                          XenosShaderStage stage,
                                          bool& out_owned);
  void ExecutePrewarmPsoJob(const Tier2PipelineContentKey& ckey);
  bool TryAdoptPrewarmedPipeline(const Tier2PipelineContentKey& ckey,
                                 SDL_GPUGraphicsPipeline** out_pipeline,
                                 uint64_t* out_wait_us = nullptr);
  void EnqueueStartupPipelinePrewarm();
  void RunBatchJobs(std::vector<PrewarmJob> jobs);
  void PrecompileFrameShaders(const Native3DFrameData& d3d);
  void PrecompileFramePipelines(const NativeFrameCommands& frame, const Native3DFrameData& d3d);
  void RecordObservedVsVariant(const Sha256Digest& ucode_hash,
                               const GuestVertexDeclKey* decl,
                               bool force_positional_interp,
                               bool filter_vs_to_ps_semantics,
                               const std::vector<uint8_t>& ps_required_sems);
  void FlushVariantManifest();
  bool LoadPipelineManifestForActiveFormat();
  void RecordObservedPipeline(const Tier2PipelineContentKey& raw_key);
  void FlushPipelineManifest();
  void MaybeSchedulePeriodicPipelineManifestFlush();

  void ExecuteRenderCommands(
      SDL_GPUCommandBuffer*& cmd,
      const NativeFrameBundle& bundle,
      uint64_t current_frame,
      bool vtx_uploaded,
      bool inline_3d_vb_uploaded,
      bool inline_3d_ib_uploaded,
      uint32_t inline_3d_vb_valid_bytes,
      const NativePredConstPatch* pred_patch,
      const NativeStatefulRtScan* rt_scan,
      bool& out_drew_to_main_color,
      uint32_t& out_color_resolves_count,
      uint32_t& out_last_full_color_resolve_alias,
      unlocked_detail::SmallAddrSet<16u>* out_resolved_protected_color = nullptr,
      bool* out_allocated_scratch = nullptr,
      bool is_partial_chunk = false);
  void DrainPendingShaderEvictions();
  void EvictShaderHandleOnUiThread(uint32_t handle);
  void ReleaseCachedBuffer(CachedBuffer& entry, bool is_index);
  void ExecuteEviction(const EvictResourceCmd& ev);
  void EnforceCacheCaps(uint64_t current_frame);
  void UpdatePipelineCount() noexcept;

  SDL_GPUDevice* device_ = nullptr;
  ShaderFormatKind shader_format_ = ShaderFormatKind::kDxbc;
  bool is_d3d12_ = false;
  uint32_t render_w_ = 0;
  uint32_t render_h_ = 0;

  SDL_GPUTexture* main_color_ = nullptr;
  SDL_GPUTexture* main_depth_ = nullptr;
  NativeDepthFormatKind main_depth_kind_ = NativeDepthFormatKind::kD24UnormS8;
  int32_t main_depth_format_ = 0;  // SDL_GPUTextureFormat resolved in Initialize()
  bool gamma_lut_is_rgba8_ = false;
  bool supports_anisotropy_ = true;
  uint32_t present_alias_addr_ = 0u;
  PresentSource pred_present_override_{};
  SDL_GPUTexture* capture_rgba8_ = nullptr;
  uint32_t capture_rgba8_w_ = 0u;
  uint32_t capture_rgba8_h_ = 0u;
  SDL_GPUTransferBuffer* capture_download_buf_ = nullptr;
  uint32_t capture_download_capacity_ = 0u;
  SDL_GPUTransferBuffer* readback_r32f_buf_ = nullptr;
  uint32_t readback_r32f_capacity_ = 0u;
  SDL_GPUTexture* white_tex_ = nullptr;
  SDL_GPUTexture* white_cube_ = nullptr;
  SDL_GPUTexture* white_3d_ = nullptr;
  SDL_GPUTexture* gamma_lut_tex_ = nullptr;
  SDL_GPUTransferBuffer* gamma_lut_transfer_buf_ = nullptr;
  std::mutex gamma_lut_mutex_;
  std::array<uint16_t, 256u * 4u> gamma_lut_staging_{};
  bool gamma_lut_dirty_ = true;
  bool gamma_lut_has_guest_ramp_ = false;
  bool white_tex_uploaded_ = false;
  bool white_cube_uploaded_ = false;
  bool white_3d_uploaded_ = false;

  SDL_GPUShader* vs_blit_ = nullptr;
  SDL_GPUShader* ps_untextured_ = nullptr;
  SDL_GPUShader* ps_textured_ = nullptr;
  SDL_GPUShader* ps_paletted_ = nullptr;
  SDL_GPUShader* ps_yuv_ = nullptr;
  SDL_GPUShader* vs_clear_rect_ = nullptr;
  SDL_GPUShader* ps_clear_rect_ = nullptr;
  SDL_GPUShader* ps_depth_resolve_ = nullptr;
  SDL_GPUShader* ps_fxaa_present_ = nullptr;
  SDL_GPUShader* ps_dummy_depth_ = nullptr;
  bool logged_missing_shaders_ = false;
  bool logged_pipeline_failure_ = false;
  uint32_t logged_tier2_shader_failures_ = 0;
  uint32_t logged_tier2_pipeline_failures_ = 0;

  SDL_GPUBuffer* vertex_buf_ = nullptr;
  uint32_t vertex_buf_capacity_ = 0;
  SDL_GPUTransferBuffer* vertex_transfer_buf_ = nullptr;
  uint32_t vertex_transfer_capacity_ = 0;
  SDL_GPUTransferBuffer* tex_transfer_buf_ = nullptr;
  uint32_t tex_transfer_capacity_ = 0;
  SDL_GPUTransferBuffer* burst_tex_transfer_buf_ = nullptr;
  uint32_t burst_tex_transfer_capacity_ = 0;

  SDL_GPUBuffer* dummy_vb_ = nullptr;
  bool dummy_vb_uploaded_ = false;
  SDL_GPUBuffer* inline_3d_vb_ = nullptr;
  uint32_t inline_3d_vb_capacity_ = 0;
  SDL_GPUBuffer* inline_3d_ib_ = nullptr;
  uint32_t inline_3d_ib_capacity_ = 0;
  SDL_GPUTransferBuffer* buf_transfer_buf_ = nullptr;
  uint32_t buf_transfer_capacity_ = 0;
  SDL_GPUTransferBuffer* burst_buf_transfer_buf_ = nullptr;
  uint32_t burst_buf_transfer_capacity_ = 0;
  bool last_vtx_uploaded_ = false;
  bool last_inline_3d_vb_uploaded_ = false;
  bool last_inline_3d_ib_uploaded_ = false;
  uint32_t last_inline_3d_vb_valid_bytes_ = 0u;

  // Mid-frame chunk accumulation state (UI-thread only; folded into the final chunk at VdSwap).
  bool chunk_drew_to_main_color_ = false;
  uint32_t chunk_color_resolves_count_ = 0u;
  uint32_t chunk_last_full_color_resolve_alias_ = 0u;
  uint64_t chunk_exec_us_accum_ = 0u;
  uint64_t chunk_upload_us_accum_ = 0u;
  uint64_t chunk_pso_pre_us_accum_ = 0u;
  uint64_t chunk_precompile_us_accum_ = 0u;
  uint64_t chunk_shader_us_accum_ = 0u;
  uint64_t chunk_pso_us_accum_ = 0u;
  uint32_t chunk_ps_jobs_accum_ = 0u;
  uint32_t chunk_vs_jobs_accum_ = 0u;
  uint32_t chunk_psos_created_accum_ = 0u;

  std::unordered_map<uint64_t, CachedTexture> texture_cache_;
  uint64_t texture_cache_bytes_ = 0;
  NativeResourcePool<TexPoolKey, SDL_GPUTexture*, TexPoolKeyHash> tex_pool_{
      512u, 192ull * 1024ull * 1024ull};
  std::unordered_map<uint32_t, CachedTexture> offscreen_rts_;
  std::unordered_map<uint32_t, CachedTexture> offscreen_depths_;
  std::unordered_map<uint32_t, CachedTexture> rt_aliases_;
  std::unordered_map<uint32_t, CachedTexture> depth_aliases_;
  std::unordered_map<uint32_t, CachedTexture> pred_rt_overrides_;
  std::unordered_map<uint32_t, CachedTexture> pred_depth_overrides_;
  std::unordered_map<uint32_t, CachedTexture> pred_offscreen_overrides_;
  NativeResourcePool<RtPoolKey, SDL_GPUTexture*, RtPoolKeyHash> rt_pool_{
      32u, 512ull * 1024ull * 1024ull};

  std::unordered_map<uint64_t, CachedBuffer> vb_cache_;
  uint64_t vb_cache_bytes_ = 0;
  NativeBufferArena vb_arena_{16u * 1024u * 1024u, 4u};
  std::vector<SDL_GPUBuffer*> vb_slabs_;
  std::unordered_map<uint64_t, CachedBuffer> ib_cache_;
  uint64_t ib_cache_bytes_ = 0;
  NativeBufferArena ib_arena_{8u * 1024u * 1024u, 4u};
  std::vector<SDL_GPUBuffer*> ib_slabs_;

  std::unordered_map<NativeSamplerKey, SDL_GPUSampler*, SamplerKeyHash> sampler_cache_;
  std::unordered_map<PipelineKey, SDL_GPUGraphicsPipeline*, PipelineKeyHash> pipeline_cache_;
  std::unordered_map<HelperPipelineKey, SDL_GPUGraphicsPipeline*, HelperPipelineKeyHash>
      helper_pipeline_cache_;
  std::unordered_map<int32_t, SDL_GPUGraphicsPipeline*> fxaa_pipelines_;
  std::unordered_map<Tier2PipelineKey, SDL_GPUGraphicsPipeline*, Tier2PipelineKeyHash>
      tier2_pipeline_cache_;

  std::mutex guest_shaders_mutex_;
  std::unordered_map<uint32_t, GuestShaderEntry> guest_shaders_;
  std::vector<uint32_t> pending_shader_evictions_;
  uint64_t next_guest_shader_gen_ = 1u;
  std::atomic<uint64_t> guest_shaders_version_{0u};
  // UI-thread-only cached snapshot of guest_shaders_ to avoid per-3D-draw mutex/refcount traffic.
  std::unordered_map<uint32_t, GuestShaderEntry> exec_guest_shaders_;
  uint64_t exec_guest_shaders_version_ = UINT64_MAX;

  std::mutex prewarm_mutex_;
  std::condition_variable prewarm_cv_;
  std::deque<PrewarmJob> batch_queue_;
  std::deque<PrewarmJob> prewarm_queue_;
  size_t prewarm_shader_jobs_queued_ = 0u;
  size_t prewarm_pso_jobs_queued_ = 0u;
  std::vector<std::thread> prewarm_workers_;
  bool prewarm_stop_ = false;
  std::atomic<bool> prewarm_stop_flag_{false};

  std::mutex prewarmed_pipelines_mutex_;
  std::unordered_map<Tier2PipelineContentKey,
                     SDL_GPUGraphicsPipeline*,
                     Tier2PipelineContentKeyHash>
      prewarmed_pipelines_;
  std::unordered_map<Tier2PipelineContentKey,
                     std::shared_ptr<InFlightPsoEntry>,
                     Tier2PipelineContentKeyHash>
      in_flight_psos_;
  std::unordered_set<Tier2PipelineContentKey, Tier2PipelineContentKeyHash> adopted_pso_keys_;
  std::atomic<uint64_t> prewarmed_psos_built_{0u};

  std::unordered_map<Tier2ShaderKey, Tier2ShaderEntry, Tier2ShaderKeyHash> tier2_vs_cache_;
  std::unordered_map<Tier2ShaderKey, Tier2ShaderEntry, Tier2ShaderKeyHash> tier2_ps_cache_;
  uint64_t ready_shader_combos_version_ = 0u;
  std::unordered_set<ReadyDrawShaderKey, ReadyDrawShaderKeyHash> ready_draw_shader_combos_;
  uint64_t next_tier2_shader_id_ = 1u;
  NativeShaderCache shader_cache_;

  std::mutex variant_manifest_mutex_;
  std::filesystem::path variant_manifest_path_;
  bool variant_manifest_loaded_ = false;
  bool variant_manifest_dirty_ = false;
  size_t variant_manifest_total_entries_ = 0u;
  std::unordered_map<Sha256Digest, std::vector<ShaderVariantManifestEntry>, Sha256DigestHash>
      variant_manifest_;

  std::mutex pipeline_manifest_write_mutex_;
  std::mutex pipeline_manifest_mutex_;
  std::filesystem::path pipeline_manifest_path_;
  bool pipeline_manifest_loaded_ = false;
  bool pipeline_manifest_dirty_ = false;
  size_t pipeline_manifest_new_since_flush_ = 0u;
  std::chrono::steady_clock::time_point pipeline_manifest_last_flush_{};
  std::atomic<bool> pipeline_manifest_flush_queued_{false};
  std::unordered_set<Tier2PipelineContentKey, Tier2PipelineContentKeyHash> pipeline_manifest_set_;
  std::vector<Tier2PipelineContentKey> pipeline_manifest_ordered_;

  std::atomic<int32_t> aniso_override_{-1};

  std::mutex evicted_feedback_mutex_;
  std::atomic<uint64_t> evicted_feedback_gen_{0u};
  BackendEvictionFeedback evicted_feedback_{};

  Stats stats_{};
  uint64_t cur_frame_upload_us_ = 0;
  uint64_t cur_frame_pso_pre_us_ = 0;
  uint64_t cur_frame_precompile_us_ = 0;
  uint64_t cur_frame_shader_us_ = 0;
  uint64_t cur_frame_pso_us_ = 0;
  uint32_t cur_frame_ps_jobs_ = 0;
  uint32_t cur_frame_vs_jobs_ = 0;
  uint32_t cur_frame_psos_created_ = 0;
  uint32_t logged_slow_frames_ = 0;
};

}  // namespace doa4::native_render
