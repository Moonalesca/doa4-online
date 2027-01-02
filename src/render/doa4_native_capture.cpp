#include "render/doa4_native_capture.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <mutex>
#include <span>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <rex/guest.h>
#include <rex/logging/log_category.h>
#include <rex/logging/logger.h>
#include <rex/memory.h>
#include <rex/savestate.h>
#include <rex/xenos/ucode.h>

#include "doa4_sdk.h"
#include "render/doa4_native_2d.h"
#include "render/doa4_native_3d.h"
#include "render/doa4_native_config.h"
#include "render/doa4_native_driver.h"
#include "render/doa4_native_shader_cache.h"
#include "render/doa4_native_texture.h"
#include "render/doa4_native_ucode_hlsl.h"
#include "rollback/rb_announce.h"

namespace doa4::native_render {
namespace {

constexpr uint32_t kDefaultRtWidth = 1280u;
constexpr uint32_t kDefaultRtHeight = 720u;
constexpr uint32_t kPhysicalMemWindowBytes = 0x20000000u;
constexpr uint32_t kTexBaseFlushCleanValue = 0xFFFF0000u;
constexpr uint32_t kClearAnyMask = 0x3Fu;
constexpr uint32_t kClearFullFlags = 0x3Fu;
constexpr uint32_t kClearColorMask = 0x0Fu;
constexpr uint32_t kClearDepthStencilMask = 0x30u;
constexpr uint32_t kResolveTargetTypeMask = 0x07u;
constexpr uint32_t kResolveTargetDepth = 0x04u;
constexpr uint32_t kResolveClearColorBit = 0x100u;
constexpr uint32_t kResolveClearDepthStencilBit = 0x200u;
constexpr uint32_t kResolveClearMask = kResolveClearColorBit | kResolveClearDepthStencilBit;
constexpr uint32_t kRbBcControlSkipResolveClearBit = 0x100u;
constexpr uint32_t kVsConstMvpStart = 21u;
constexpr uint32_t kVsConstUvScale = 200u;
constexpr uint32_t kVsConstStrideBytes = 16u;
constexpr uint32_t kShaderConstRegCount = 256u;
constexpr uint32_t kShaderConstFloatCount = kShaderConstRegCount * 4u;
constexpr uint32_t kTextureFetchStrideBytes = 24u;
constexpr uint32_t kVertexFetchStrideBytes = 8u;
constexpr uint32_t kVertexFetchSlotCount = 18u;
constexpr uint32_t kVertexFetchSlotBase = 78u;
constexpr uint32_t kMaxCaptureTexFailLogs = 5u;
constexpr uint32_t kMaxShaderContainerSectionBytes = 65536u;
constexpr uint32_t kMinShaderContainerHeaderBytes = 0x18u;

// Additional verified DOA4 D3dDevice / resource offsets (re/ r25_all_asm, r29_W9, r29_N7).
constexpr uint32_t kDevPaClClipCntlOffset = 0x2D84u;
constexpr uint32_t kDevPaSuPolyOffsetFrontOffsetOffset = 0x2E94u;
constexpr uint32_t kPaClClipCntlClipDisableBit = 1u << 16u;
constexpr uint32_t kPaSuScModeCntlPrimResetEnableBit = 1u << 21u;
constexpr uint32_t kTexFetchBaseAddrOffset = 0x14u;
constexpr uint32_t kTexFetch3Offset = 0x1Cu;
constexpr uint32_t kTexFetch5Offset = 0x24u;
constexpr uint32_t kResVbFetchDw0Offset = 0x0Cu;
constexpr uint32_t kResVbFetchDw1Offset = 0x10u;
constexpr uint32_t kResIbAddressOffset = 0x0Cu;
constexpr uint32_t kResSurfaceViewFlag = 0x02000000u;
constexpr uint32_t kIbCommon32BitFlag = 0x80000000u;
constexpr uint32_t kDeclElemCountOffset = 0x08u;
constexpr uint32_t kDeclElementsOffset = 0x24u;
constexpr uint32_t kDeclElementStrideBytes = 12u;
constexpr uint32_t kEndianMode8In32 = 2u;
constexpr uint32_t kMaxStreamingVbBytes = 2u * 1024u * 1024u;
constexpr size_t kMaxInlineVbFrameBytes = 64u * 1024u * 1024u;
constexpr uint32_t kMaxStreamingIbBytes = 256u * 1024u;
constexpr size_t kMaxInlineIbFrameIndices = 4u * 1024u * 1024u;
constexpr size_t kMaxStreamingIbRawBytes = 16u * 1024u * 1024u;
constexpr uint32_t kFetchDescCacheSize = 512u;
constexpr uint32_t kVertexDeclCacheSize = 128u;
constexpr uint32_t kBufHitCacheSize = 256u;
constexpr uint32_t kTexSlotCount = 20u;

// Verified DOA4 Photo Mode / Album guest globals & SaveMenuState offsets (re/ Round 34).
constexpr uint32_t kSaveMenuBuildSaveImageOffset = 0x0Cu;
constexpr uint32_t kSaveMenuThumbnailsEnabledOffset = 0x14u;
constexpr uint32_t kGlobalPhotoAutofocusTextures = 0x830C5630u;  // 2 sets x 55 D3dTexture*
constexpr uint32_t kPhotoAutofocusPointCount = 55u;
constexpr uint32_t kGlobalPhotoFocusDepthTexture = 0x830C583Cu;
constexpr uint32_t kGlobalPhotoAutofocusSetIndex = 0x830C5898u;
constexpr uint32_t kGlobalPhotoFocusAnchorY = 0x83101374u;
constexpr uint32_t kGlobalPhotoFocusAnchorX = 0x831013C8u;
constexpr uint32_t kGlobalSaveThumbnailTexture = 0x831A4F18u;
constexpr uint32_t kGlobalSceneDepthTexture = 0x831A6090u;
constexpr uint32_t kGlobalPhotoFocusDepthReadPending = 0x831A60CCu;
constexpr uint32_t kGlobalPostPassRequestWord0 = 0x831A62A0u;
constexpr uint32_t kGlobalSubframeAccumTexture = 0x831A636Cu;
constexpr uint32_t kGlobalScreenTextures = 0x8357A138u;      // D3dTexture*[2]
constexpr uint32_t kGlobalScreenTextureIndex = 0x8357A140u;  // uint (0 or 1)

std::atomic<uint64_t> g_capture_tex_failed{0u};
std::atomic<uint32_t> g_capture_tex_fail_logged{0u};
std::atomic<uint64_t> g_local_protect_epoch{0u};
std::atomic<bool> g_pending_immediate_draw_active{false};
std::atomic<bool> g_low_spec_shadows{true};
std::atomic<bool> g_low_spec_dof{true};
std::atomic<bool> g_low_spec_bloom{true};
std::atomic<int32_t> g_low_spec_fur{2};
std::atomic<int32_t> g_low_spec_reflections{2};
std::atomic<int32_t> g_low_spec_shadow_scale{100};

void RefreshLowSpecOptionsSnapshot() noexcept {
  g_low_spec_shadows.store(rex::cvar::Query<bool>("doa4_native_shadows"),
                           std::memory_order_relaxed);
  g_low_spec_dof.store(rex::cvar::Query<bool>("doa4_native_dof"), std::memory_order_relaxed);
  g_low_spec_bloom.store(rex::cvar::Query<bool>("doa4_native_bloom"), std::memory_order_relaxed);
  g_low_spec_fur.store(NormalizeNativeFurMode(rex::cvar::Query<int32_t>("doa4_native_fur")),
                       std::memory_order_relaxed);
  g_low_spec_reflections.store(
      NormalizeNativeReflectionsMode(rex::cvar::Query<int32_t>("doa4_native_reflections")),
      std::memory_order_relaxed);
  g_low_spec_shadow_scale.store(
      NormalizeNativeShadowScalePct(rex::cvar::Query<int32_t>("doa4_native_shadow_scale")),
      std::memory_order_relaxed);
}

void RecordCaptureTexFailure(const char* reason, uint32_t tex_addr, const uint32_t fetch[6]) {
  g_capture_tex_failed.fetch_add(1u, std::memory_order_relaxed);
  const uint32_t prev = g_capture_tex_fail_logged.fetch_add(1u, std::memory_order_relaxed);
  if (prev < kMaxCaptureTexFailLogs) {
    REXLOG_WARN(
        "[doa4][NATIVE] texture capture failed ({}): tex_addr=0x{:08X} "
        "fetch=[0x{:08X}, 0x{:08X}, 0x{:08X}, 0x{:08X}, 0x{:08X}, 0x{:08X}]",
        reason, tex_addr, fetch[0], fetch[1], fetch[2], fetch[3], fetch[4], fetch[5]);
  }
}

struct ShaderUsageSummary {
  bool is_vs = false;
  bool has_vfetch_patches = false;
  bool const_compacted = false;
  bool uses_bools = false;
  bool uses_loops = false;
  uint16_t const_vec4_count = 256u;
  uint16_t packed_vec4_count = 256u;
  uint32_t used_tex_mask = 0u;
  uint32_t used_vf_mask = 0u;
  uint32_t sq_program_cntl = 0u;
  uint32_t sq_context_misc = 0u;
  uint64_t const_ranges_hash = 0u;
  std::vector<XenosConstSlotRange> const_ranges{};
};

struct CachedTexSpan {
  uint32_t phys_base = 0u;
  uint32_t start = 0u;
  uint32_t end = 0u;
  uint32_t mip_phys_base = 0u;
  uint32_t mip_start = 0u;
  uint32_t mip_end = 0u;
  uint32_t mip_count = 1u;
  uint64_t last_ref_epoch = 0u;
};

struct CachedVbSpan {
  uint32_t phys_base = 0u;
  uint32_t start = 0u;
  uint32_t end = 0u;
  uint64_t base_key = 0u;
  uint64_t last_ref_epoch = 0u;
};

struct CachedIbEntry {
  uint32_t phys_base = 0u;
  uint32_t start = 0u;
  uint32_t end = 0u;
  uint64_t base_key = 0u;
  uint32_t expanded_count = 0u;
  NativePrimTopology topology = NativePrimTopology::kTriangleList;
  uint64_t last_ref_epoch = 0u;
};

struct ActiveBufVersion {
  uint32_t phys_base = 0u;
  uint64_t version = 0u;
};

struct VbDirtyHistory {
  uint64_t last_dirty_frame = 0u;
  uint8_t streak = 0u;
};

constexpr uint64_t kSoftEvictedTtlFrames = 16u;

struct SoftEvictedSpan {
  uint32_t start = 0u;
  uint32_t end = 0u;
  uint64_t evicted_frame = 0u;
};

struct StreamingVbEntry {
  uint64_t last_used_frame = 0u;
  uint64_t last_hash_frame = std::numeric_limits<uint64_t>::max();
  uint64_t last_content_hash = 0u;
  uint32_t last_byte_size = 0u;
  uint16_t unchanged_frames = 0u;
};

struct StreamingIbEntry {
  uint64_t last_used_frame = 0u;
  uint64_t last_hash_frame = std::numeric_limits<uint64_t>::max();
  uint64_t last_content_hash = 0u;
  uint32_t last_hash_start = 0u;
  uint32_t last_byte_size = 0u;
  uint16_t unchanged_frames = 0u;
};

struct StreamingIbSliceKey {
  uint32_t phys = 0u;
  uint32_t start_index = 0u;
  uint32_t index_count = 0u;
  uint32_t prim_type = 0u;
  uint32_t reset_index = 0u;
  uint8_t flags = 0u;  // bit 0 = is_32bit, bit 1 = reset_enabled
  bool operator==(const StreamingIbSliceKey&) const noexcept = default;
};

struct StreamingIbSliceKeyHash {
  size_t operator()(const StreamingIbSliceKey& k) const noexcept {
    uint64_t h = (static_cast<uint64_t>(k.phys) << 32u) | static_cast<uint64_t>(k.start_index);
    h ^= (static_cast<uint64_t>(k.index_count) << 17u) ^ static_cast<uint64_t>(k.reset_index);
    h ^= (static_cast<uint64_t>(k.prim_type) << 8u) | static_cast<uint64_t>(k.flags);
    h ^= h >> 33u;
    h *= 0xFF51AFD7ED558CCDULL;
    h ^= h >> 33u;
    return static_cast<size_t>(h);
  }
};

struct StreamingIbSliceVal {
  uint32_t inline_first = 0u;
  uint32_t inline_count = 0u;
  NativePrimTopology topology = NativePrimTopology::kTriangleList;
  uint32_t raw_offset = 0u;
  uint32_t raw_size = 0u;
};

struct FetchDescCacheEntry {
  bool valid = false;
  bool ok = false;
  uint32_t fetch[6]{};
  DecodedTextureInfo info{};
};

struct VertexDeclCacheEntry {
  bool valid = false;
  uint32_t decl_va = 0u;
  uint32_t elem_count = 0u;
  uint8_t stream_strides[16]{};
  uint8_t raw_elems[32u * kDeclElementStrideBytes]{};
  GuestVertexDeclKey decl{};
  uint64_t decl_hash = 0u;
};

struct TexSlotCacheEntry {
  uint64_t cache_gen = 0u;
  uint64_t last_ref_epoch = 0u;
  uint32_t tex_addr = 0u;
  uint32_t phys_base = 0u;
  uint32_t mip_phys_base = 0u;
  uint8_t raw_fetch_be[kTextureFetchStrideBytes]{};
  Draw3DTexBinding binding{};
};

struct VbHitCacheEntry {
  uint64_t cache_gen = 0u;
  uint64_t last_ref_epoch = 0u;
  uint32_t phys = 0u;
  uint32_t byte_size = 0u;
  uint8_t endian = 0u;
  uint64_t vb_key = 0u;
};

struct IbHitCacheEntry {
  uint64_t cache_gen = 0u;
  uint64_t last_ref_epoch = 0u;
  uint32_t ib_phys = 0u;
  uint32_t start_index = 0u;
  uint32_t index_count = 0u;
  uint32_t prim_type = 0u;
  uint32_t reset_index = 0u;
  uint8_t flags = 0u;
  uint64_t ib_key = 0u;
  uint32_t expanded_count = 0u;
  NativePrimTopology topology = NativePrimTopology::kTriangleList;
};

uint64_t HashBufferBytes64(const uint8_t* data, uint32_t byte_size) noexcept {
  uint64_t h = 0xCBF29CE484222325ULL ^ static_cast<uint64_t>(byte_size);
  constexpr uint64_t kPrime = 0x100000001B3ULL;
  uint32_t off = 0u;
  for (; off + 8u <= byte_size; off += 8u) {
    uint64_t w = 0u;
    std::memcpy(&w, data + off, sizeof(w));
    h ^= w;
    h *= kPrime;
  }
  for (; off < byte_size; ++off) {
    h ^= static_cast<uint64_t>(data[off]);
    h *= kPrime;
  }
  h ^= h >> 33u;
  h *= 0xFF51AFD7ED558CCDULL;
  h ^= h >> 33u;
  return h;
}

struct StreamingSliceKey {
  uint32_t phys = 0u;
  uint32_t byte_size = 0u;
  bool operator==(const StreamingSliceKey&) const noexcept = default;
};

struct StreamingSliceKeyHash {
  size_t operator()(const StreamingSliceKey& k) const noexcept {
    uint64_t h = (static_cast<uint64_t>(k.phys) << 32u) | static_cast<uint64_t>(k.byte_size);
    h ^= h >> 33u;
    h *= 0xFF51AFD7ED558CCDULL;
    h ^= h >> 33u;
    return static_cast<size_t>(h);
  }
};

struct PendingBufKey {
  uint64_t key = 0u;
  bool is_index = false;
  bool operator==(const PendingBufKey&) const noexcept = default;
};

struct PendingBufKeyHash {
  size_t operator()(const PendingBufKey& k) const noexcept {
    return static_cast<size_t>(k.key ^ (k.is_index ? 0x9E3779B97F4A7C15ULL : 0ULL));
  }
};

struct PendingImmediateDraw {
  bool active = false;
  bool is_3d = false;
  bool has_decl = false;
  uint32_t prim_type = 0u;
  uint32_t vertex_count = 0u;
  uint32_t stride = 0u;
  uint32_t vertex_ptr = 0u;
  Draw2DCmd cmd{};
  Draw3DCmd draw3d{};
};

struct CaptureState {
  std::mutex mutex;
  NativeFrameCommands current_frame{};
  Native3DFrameData current_d3d{};
  std::vector<TextureUploadCmd> pending_uploads{};
  std::unordered_map<uint64_t, size_t> pending_upload_indices{};
  std::vector<BufferUploadCmd> pending_buf_uploads{};
  std::unordered_map<PendingBufKey, size_t, PendingBufKeyHash> pending_buf_upload_indices{};
  std::vector<EvictResourceCmd> pending_evictions{};
  PendingImmediateDraw pending_draw{};
  std::unordered_map<uint64_t, CachedTexSpan> uploaded_tex_keys{};
  std::unordered_map<uint64_t, CachedVbSpan> uploaded_vb_keys{};
  std::unordered_map<uint64_t, CachedIbEntry> uploaded_ib_keys{};
  PhysSpanMask512 tex_span_mask{};
  PhysSpanMask512 vb_span_mask{};
  PhysSpanMask512 ib_span_mask{};
  GuestPageValidationCache page_validation_cache{};
  std::span<const std::byte> cached_phys_span{};
  std::unordered_map<uint64_t, ActiveBufVersion> active_vb_version{};
  std::unordered_map<uint64_t, ActiveBufVersion> active_ib_version{};
  uint64_t frame_counter = 0u;
  uint64_t ref_epoch = 1u;
  std::unordered_map<uint32_t, VbDirtyHistory> vb_dirty_history{};
  std::unordered_map<uint32_t, StreamingVbEntry> streaming_vb_phys{};  // phys -> streaming state
  std::unordered_map<StreamingSliceKey, uint32_t, StreamingSliceKeyHash>
      frame_streaming_vb_slices{};
  std::unordered_map<uint32_t, VbDirtyHistory> ib_dirty_history{};
  std::unordered_map<uint32_t, StreamingIbEntry> streaming_ib_phys{};  // phys -> streaming state
  std::unordered_map<StreamingIbSliceKey, StreamingIbSliceVal, StreamingIbSliceKeyHash>
      frame_streaming_ib_slices{};
  std::vector<uint8_t> frame_streaming_ib_raw{};
  // 16-frame TTL bridge tracking small VBs/IBs soft-evicted on a prior draw so subsequent
  // hard write faults or MmSetAddressProtect(READWRITE) invalidations (including across
  // double-buffered even/odd frames) still promote them.
  std::unordered_map<uint32_t, SoftEvictedSpan> recent_soft_evicted_vbs{};
  std::unordered_map<uint32_t, SoftEvictedSpan> recent_soft_evicted_ibs{};
  std::unordered_set<uint32_t> frame_referenced_tex_phys{};
  std::unordered_set<uint32_t> frame_referenced_vb_phys{};
  std::unordered_set<uint32_t> frame_referenced_ib_phys{};
  std::unordered_set<uint32_t> frame_referenced_rt_addrs{};
  std::unordered_set<uint32_t> pending_post_evict_tex_phys{};
  std::unordered_set<uint32_t> pending_post_evict_vb_phys{};
  std::unordered_set<uint32_t> pending_post_evict_ib_phys{};
  std::unordered_set<uint32_t> pending_post_evict_rt_addrs{};
  uint64_t next_buf_version = 1u;
  uint64_t last_write_dirty_gen = 0u;
  uint64_t last_soft_dirty_gen = 0u;
  uint64_t last_evicted_feedback_gen = 0u;
  std::vector<std::pair<uint32_t, uint32_t>> dirty_watch_ranges_scratch{};
  std::vector<uint64_t> evicted_tex_scratch{};
  std::vector<uint64_t> evicted_vb_scratch{};
  std::vector<uint64_t> evicted_ib_scratch{};
  std::vector<uint32_t> dirty_tex_phys_scratch{};
  std::vector<uint32_t> pre_evict_vb_phys_scratch{};
  std::vector<uint32_t> dirty_small_vb_phys_scratch{};
  std::vector<uint32_t> pre_evict_ib_phys_scratch{};
  std::vector<uint32_t> dirty_small_ib_phys_scratch{};
  std::unordered_map<uint32_t, ShaderUsageSummary> registered_shaders{};
  uint32_t last_vs_handle = 0u;
  const ShaderUsageSummary* last_vs_summary = nullptr;
  uint32_t last_ps_handle = 0u;
  const ShaderUsageSummary* last_ps_summary = nullptr;
  std::unordered_set<uint32_t> dirty_tex_addrs{};
  std::unordered_set<uint32_t> known_rt_addrs{};
  std::unordered_map<uint32_t, bool> rt_alias_addrs{};  // dest_tex_addr -> RB_COPY_DEST_INFO::copy_dest_swap
  std::unordered_set<uint32_t> depth_alias_addrs{};
  uint32_t last_vs_const_raw[kShaderConstFloatCount]{};
  uint32_t last_vs_const_offset = 0u;
  uint32_t last_vs_const_floats = 0u;
  uint64_t last_vs_const_layout_hash = 0u;
  uint32_t last_ps_const_raw[kShaderConstFloatCount]{};
  uint32_t last_ps_const_offset = 0u;
  uint32_t last_ps_const_floats = 0u;
  uint64_t last_ps_const_layout_hash = 0u;
  FetchDescCacheEntry fetch_desc_cache[kFetchDescCacheSize]{};
  VertexDeclCacheEntry vertex_decl_cache[kVertexDeclCacheSize]{};
  uint64_t tex_binding_cache_gen = 1u;
  TexSlotCacheEntry tex_slot_cache[kTexSlotCount]{};
  uint64_t buf_cache_gen = 1u;
  VbHitCacheEntry vb_hit_cache[kBufHitCacheSize]{};
  IbHitCacheEntry ib_hit_cache[kBufHitCacheSize]{};
  bool last_blend_valid = false;
  uint32_t last_blend_flags = 0u;
  uint32_t last_rb_blend0 = 0u;
  uint32_t last_rb_cmask = 0u;
  NativeBlendKey last_blend_key{};
  bool last_ds_valid = false;
  bool last_ds_has_depth = false;
  uint32_t last_rb_depthctrl = 0u;
  uint32_t last_rb_stencil_ref_mask = 0u;
  uint32_t last_rb_stencil_ref_mask_bf = 0u;
  NativeDepthStencilKey last_ds_key{};
  bool last_raster_valid = false;
  uint32_t last_pa_su_sc_mode_cntl = 0u;
  uint32_t last_pa_cl_clip_cntl = 0u;
  uint32_t last_poly_front_scale_raw = 0u;
  uint32_t last_poly_front_offset_raw = 0u;
  uint32_t last_poly_back_scale_raw = 0u;
  uint32_t last_poly_back_offset_raw = 0u;
  NativeRasterizerKey last_raster_key{};
  uint32_t chunks_emitted_this_frame = 0u;
  bool has_last_set_rt = false;
  SetRenderTargetCmd last_set_rt_cmd{};
  bool has_last_set_ds = false;
  SetDepthStencilCmd last_set_ds_cmd{};
  uint32_t current_rt_w = kDefaultRtWidth;
  uint32_t current_rt_h = kDefaultRtHeight;
  uint32_t current_ds_w = kDefaultRtWidth;
  uint32_t current_ds_h = kDefaultRtHeight;
  bool has_color_rt = true;
  bool has_depth_rt = true;
  bool in_begin_frame_tiling = false;
  bool suppress_internal_clears = false;
  bool suppress_tiling_resolves = false;
  bool tiling_active = false;
  uint32_t suppress_draw_depth = 0u;
  uint32_t suppress_resolve_count = 0u;
  uint64_t suppress_resolve_mask = 0u;  // bit i = 1 iff nesting level i suppresses resolves
  uint32_t shadow_pass_suppress_depth = 0u;
  uint32_t shadow_pass_scale_depth = 0u;
  uint32_t reflection_pass_depth = 0u;
  uint64_t reflection_suppress_mask = 0u;
  uint64_t reflection_scale_mask = 0u;
  uint16_t offscreen_scale_stack[16] = {};
  uint32_t offscreen_scale_depth = 0u;
  bool fur_filter_active = false;
  int32_t fur_filter_mode = 2;
  uint32_t fur_shell_index = 0u;
  uint64_t cur_frame_untile_us = 0u;
  uint64_t cur_frame_drain_us = 0u;
  uint64_t cur_frame_tex_uploads = 0u;
  CaptureTelemetry telemetry{};
};

void ResetSuppressionStateLocked(CaptureState& state) noexcept {
  state.suppress_draw_depth = 0u;
  state.suppress_resolve_count = 0u;
  state.suppress_resolve_mask = 0u;
  state.shadow_pass_suppress_depth = 0u;
  state.shadow_pass_scale_depth = 0u;
  state.reflection_pass_depth = 0u;
  state.reflection_suppress_mask = 0u;
  state.reflection_scale_mask = 0u;
  state.offscreen_scale_depth = 0u;
  state.fur_filter_active = false;
  state.fur_filter_mode = 2;
  state.fur_shell_index = 0u;
}

inline uint16_t ActiveOffscreenScalePctLocked(const CaptureState& state) noexcept {
  if (state.offscreen_scale_depth == 0u) {
    return 100u;
  }
  const uint32_t idx =
      (state.offscreen_scale_depth <= 16u) ? (state.offscreen_scale_depth - 1u) : 15u;
  return state.offscreen_scale_stack[idx];
}

void PushOffscreenScaleLocked(CaptureState& state, uint16_t scale_pct) noexcept {
  if (state.offscreen_scale_depth < 16u) {
    state.offscreen_scale_stack[state.offscreen_scale_depth] = scale_pct;
  }
  ++state.offscreen_scale_depth;
}

void PopOffscreenScaleLocked(CaptureState& state) noexcept {
  if (state.offscreen_scale_depth == 0u) {
    return;
  }
  --state.offscreen_scale_depth;
}

inline bool IsSuppressingDrawsLocked(const CaptureState& state) noexcept {
  return state.suppress_draw_depth > 0u;
}

void PushSuppressDrawsLocked(CaptureState& state, bool suppress_resolves) noexcept {
  if (state.suppress_draw_depth < 64u) {
    const uint64_t bit = uint64_t{1u} << state.suppress_draw_depth;
    if (suppress_resolves) {
      state.suppress_resolve_mask |= bit;
      ++state.suppress_resolve_count;
    } else {
      state.suppress_resolve_mask &= ~bit;
    }
  } else if (suppress_resolves) {
    ++state.suppress_resolve_count;
  }
  ++state.suppress_draw_depth;
}

void PopSuppressDrawsLocked(CaptureState& state) noexcept {
  if (state.suppress_draw_depth == 0u) {
    return;
  }
  --state.suppress_draw_depth;
  if (state.suppress_draw_depth < 64u) {
    const uint64_t bit = uint64_t{1u} << state.suppress_draw_depth;
    if ((state.suppress_resolve_mask & bit) != 0u) {
      state.suppress_resolve_mask &= ~bit;
      if (state.suppress_resolve_count > 0u) {
        --state.suppress_resolve_count;
      }
    }
  }
}

CaptureState& GetState() {
  static CaptureState state;
  return state;
}

inline uint16_t LoadBeU16(const uint8_t* ptr) noexcept {
  return rex::memory::load_and_swap<uint16_t>(ptr);
}

inline uint32_t LoadBeU32(const uint8_t* ptr) noexcept {
  return rex::memory::load_and_swap<uint32_t>(ptr);
}

inline int32_t LoadBeI32(const uint8_t* ptr) noexcept {
  return static_cast<int32_t>(LoadBeU32(ptr));
}

inline float LoadBeF32(const uint8_t* ptr) noexcept {
  return std::bit_cast<float>(LoadBeU32(ptr));
}

inline const uint8_t* GuestConstPtr(uint8_t* base, uint32_t guest_addr) noexcept {
  if (base == nullptr || guest_addr == 0u) {
    return nullptr;
  }
  return rex::memory::GuestPtr(base, guest_addr);
}

inline bool IsPhysMappedGuestVa(uint32_t va) noexcept {
  return va < kPhysicalMemWindowBytes || va >= 0xA0000000u;
}

inline uint64_t MixFnv1aU32(uint64_t h, uint32_t v) noexcept {
  for (uint32_t i = 0u; i < 4u; ++i) {
    h ^= static_cast<uint64_t>((v >> (i * 8u)) & 0xFFu);
    h *= 0x100000001B3ULL;
  }
  return h;
}

inline uint64_t ComputeVbKey(uint32_t phys, uint32_t byte_size, uint8_t endian) noexcept {
  uint64_t h = 0xCBF29CE484222325ULL;
  h = MixFnv1aU32(h, phys);
  h = MixFnv1aU32(h, byte_size);
  h = MixFnv1aU32(h, static_cast<uint32_t>(endian));
  return h != 0u ? h : 1u;
}

inline uint64_t ComputeIbKey(uint32_t phys,
                             uint32_t start_index,
                             uint32_t index_count,
                             bool is_32bit,
                             uint32_t prim_type,
                             bool reset_enabled,
                             uint32_t reset_index) noexcept {
  uint64_t h = 0xCBF29CE484222325ULL;
  h = MixFnv1aU32(h, phys);
  h = MixFnv1aU32(h, start_index);
  h = MixFnv1aU32(h, index_count);
  h = MixFnv1aU32(h, (is_32bit ? 1u : 0u) | (reset_enabled ? 2u : 0u) | (prim_type << 8u));
  h = MixFnv1aU32(h, reset_index);
  return h != 0u ? h : 1u;
}

inline bool HasPendingBufUploadLocked(const CaptureState& state,
                                      uint64_t key,
                                      bool is_index) noexcept {
  return state.pending_buf_upload_indices.contains(PendingBufKey{key, is_index});
}

void RebuildPendingUploadIndicesLocked(CaptureState& state) {
  state.pending_upload_indices.clear();
  state.pending_upload_indices.reserve(state.pending_uploads.size());
  for (size_t i = 0u; i < state.pending_uploads.size(); ++i) {
    state.pending_upload_indices.emplace(state.pending_uploads[i].key, i);
  }
}

void RebuildPendingBufUploadIndicesLocked(CaptureState& state) {
  state.pending_buf_upload_indices.clear();
  state.pending_buf_upload_indices.reserve(state.pending_buf_uploads.size());
  for (size_t i = 0u; i < state.pending_buf_uploads.size(); ++i) {
    state.pending_buf_upload_indices.emplace(
        PendingBufKey{state.pending_buf_uploads[i].key, state.pending_buf_uploads[i].is_index}, i);
  }
}

template <typename TMap>
void EraseEntriesForPhys(TMap& map, uint32_t phys_base, CaptureState* bump_buf_state = nullptr) {
  bool erased = false;
  for (auto it = map.begin(); it != map.end();) {
    if (it->second.phys_base == phys_base) {
      it = map.erase(it);
      erased = true;
    } else {
      ++it;
    }
  }
  if (erased && bump_buf_state != nullptr) {
    ++bump_buf_state->buf_cache_gen;
  }
}

inline void ClearShaderSummaryCacheLocked(CaptureState& state) noexcept {
  state.last_vs_handle = 0u;
  state.last_vs_summary = nullptr;
  state.last_ps_handle = 0u;
  state.last_ps_summary = nullptr;
}

void SortAndUniqueU32(std::vector<uint32_t>& v) noexcept {
  if (v.size() > 1u) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
  }
}

bool AnyRangeOverlapsMask(const PhysSpanMask512& mask,
                          const std::vector<std::pair<uint32_t, uint32_t>>& ranges) noexcept {
  for (const auto& r : ranges) {
    if (mask.Overlaps(r.first, r.second)) {
      return true;
    }
  }
  return false;
}

void AddTexSpansLocked(CaptureState& state, const CachedTexSpan& s) noexcept {
  state.tex_span_mask.AddSpan(s.start, s.end);
  if (s.mip_end > s.mip_start) {
    state.tex_span_mask.AddSpan(s.mip_start, s.mip_end);
  }
}

void RemoveTexSpansLocked(CaptureState& state, const CachedTexSpan& s) noexcept {
  state.tex_span_mask.RemoveSpan(s.start, s.end);
  if (s.mip_end > s.mip_start) {
    state.tex_span_mask.RemoveSpan(s.mip_start, s.mip_end);
  }
}

template <typename MapIter>
MapIter EraseTexKeyIterLocked(CaptureState& state, MapIter it) {
  RemoveTexSpansLocked(state, it->second);
  ++state.tex_binding_cache_gen;
  return state.uploaded_tex_keys.erase(it);
}

std::pair<std::unordered_map<uint64_t, CachedTexSpan>::iterator, bool> InsertOrAssignTexKeyLocked(
    CaptureState& state,
    uint64_t key,
    const CachedTexSpan& span) {
  auto [it, inserted] = state.uploaded_tex_keys.emplace(key, span);
  if (inserted) {
    AddTexSpansLocked(state, span);
  } else {
    RemoveTexSpansLocked(state, it->second);
    it->second = span;
    AddTexSpansLocked(state, span);
  }
  ++state.tex_binding_cache_gen;
  return {it, inserted};
}

void EraseTexKeyLocked(CaptureState& state, uint64_t key) {
  if (auto it = state.uploaded_tex_keys.find(key); it != state.uploaded_tex_keys.end()) {
    EraseTexKeyIterLocked(state, it);
  }
}

void EraseEntriesForTexPhysLocked(CaptureState& state, uint32_t phys_base) {
  if (state.tex_span_mask.Empty()) {
    return;
  }
  for (auto it = state.uploaded_tex_keys.begin(); it != state.uploaded_tex_keys.end();) {
    if (it->second.phys_base == phys_base ||
        (it->second.mip_phys_base != 0u && it->second.mip_phys_base == phys_base)) {
      it = EraseTexKeyIterLocked(state, it);
    } else {
      ++it;
    }
  }
}

template <typename MapIter>
MapIter EraseVbKeyIterLocked(CaptureState& state, MapIter it) {
  state.vb_span_mask.RemoveSpan(it->second.start, it->second.end);
  ++state.buf_cache_gen;
  return state.uploaded_vb_keys.erase(it);
}

void EmplaceOrAssignVbKeyLocked(CaptureState& state, uint64_t key, const CachedVbSpan& span) {
  auto [it, inserted] = state.uploaded_vb_keys.emplace(key, span);
  if (inserted) {
    state.vb_span_mask.AddSpan(span.start, span.end);
  } else {
    state.vb_span_mask.RemoveSpan(it->second.start, it->second.end);
    it->second = span;
    state.vb_span_mask.AddSpan(span.start, span.end);
  }
}

void EraseEntriesForVbPhysLocked(CaptureState& state, uint32_t phys_base) {
  if (state.vb_span_mask.Empty()) {
    return;
  }
  for (auto it = state.uploaded_vb_keys.begin(); it != state.uploaded_vb_keys.end();) {
    if (it->second.phys_base == phys_base) {
      it = EraseVbKeyIterLocked(state, it);
    } else {
      ++it;
    }
  }
}

template <typename MapIter>
MapIter EraseIbKeyIterLocked(CaptureState& state, MapIter it) {
  state.ib_span_mask.RemoveSpan(it->second.start, it->second.end);
  ++state.buf_cache_gen;
  return state.uploaded_ib_keys.erase(it);
}

void EmplaceOrAssignIbKeyLocked(CaptureState& state, uint64_t key, const CachedIbEntry& entry) {
  auto [it, inserted] = state.uploaded_ib_keys.emplace(key, entry);
  if (inserted) {
    state.ib_span_mask.AddSpan(entry.start, entry.end);
  } else {
    state.ib_span_mask.RemoveSpan(it->second.start, it->second.end);
    it->second = entry;
    state.ib_span_mask.AddSpan(entry.start, entry.end);
  }
}

void EraseEntriesForIbPhysLocked(CaptureState& state, uint32_t phys_base) {
  if (state.ib_span_mask.Empty()) {
    return;
  }
  for (auto it = state.uploaded_ib_keys.begin(); it != state.uploaded_ib_keys.end();) {
    if (it->second.phys_base == phys_base) {
      it = EraseIbKeyIterLocked(state, it);
    } else {
      ++it;
    }
  }
}

void ErasePendingTexUploadsForPhysLocked(CaptureState& state, uint32_t phys_base) {
  if (phys_base == 0u || state.pending_uploads.empty()) {
    return;
  }
  const size_t old_size = state.pending_uploads.size();
  state.pending_uploads.erase(
      std::remove_if(state.pending_uploads.begin(), state.pending_uploads.end(),
                     [phys_base](const TextureUploadCmd& u) noexcept {
                       return u.phys_addr == phys_base ||
                              (u.mip_phys_addr != 0u && u.mip_phys_addr == phys_base);
                     }),
      state.pending_uploads.end());
  if (state.pending_uploads.size() != old_size) {
    RebuildPendingUploadIndicesLocked(state);
  }
}

void ErasePendingBufUploadsForPhysLocked(CaptureState& state, uint32_t phys_base, bool is_index) {
  if (phys_base == 0u || state.pending_buf_uploads.empty()) {
    return;
  }
  const size_t old_size = state.pending_buf_uploads.size();
  state.pending_buf_uploads.erase(
      std::remove_if(state.pending_buf_uploads.begin(), state.pending_buf_uploads.end(),
                     [phys_base, is_index](const BufferUploadCmd& u) noexcept {
                       return u.is_index == is_index && u.phys_addr == phys_base;
                     }),
      state.pending_buf_uploads.end());
  if (state.pending_buf_uploads.size() != old_size) {
    RebuildPendingBufUploadIndicesLocked(state);
  }
}

void RecordVbDirtyAndMaybePromoteLocked(CaptureState& state, uint32_t phys_base) {
  if (phys_base == 0u) {
    return;
  }
  auto [it, inserted] =
      state.vb_dirty_history.emplace(phys_base, VbDirtyHistory{state.frame_counter, 1u});
  if (!inserted) {
    // Require distinct frames so same-frame double-invalidations during loading/init do not
    // falsely promote a static VB.
    if (state.frame_counter == it->second.last_dirty_frame) {
      return;
    }
    if (state.frame_counter <= it->second.last_dirty_frame + 8u) {
      it->second.streak = static_cast<uint8_t>(std::min<uint32_t>(it->second.streak + 1u, 10u));
    } else {
      it->second.streak = 1u;
    }
    it->second.last_dirty_frame = state.frame_counter;
  }
  if (it->second.streak >= 3u) {
    auto [sit, sinserted] =
        state.streaming_vb_phys.emplace(phys_base, StreamingVbEntry{state.frame_counter});
    if (sinserted) {
      ++state.buf_cache_gen;
      state.telemetry.stream_vb_promotions += 1u;
    } else {
      sit->second.last_used_frame = state.frame_counter;
      sit->second.unchanged_frames = 0u;
    }
  }
}

void RecordIbDirtyAndMaybePromoteLocked(CaptureState& state, uint32_t phys_base) {
  if (phys_base == 0u) {
    return;
  }
  auto [it, inserted] =
      state.ib_dirty_history.emplace(phys_base, VbDirtyHistory{state.frame_counter, 1u});
  if (!inserted) {
    if (state.frame_counter == it->second.last_dirty_frame) {
      return;
    }
    if (state.frame_counter <= it->second.last_dirty_frame + 8u) {
      it->second.streak = static_cast<uint8_t>(std::min<uint32_t>(it->second.streak + 1u, 10u));
    } else {
      it->second.streak = 1u;
    }
    it->second.last_dirty_frame = state.frame_counter;
  }
  if (it->second.streak >= 3u) {
    auto [sit, sinserted] =
        state.streaming_ib_phys.emplace(phys_base, StreamingIbEntry{state.frame_counter});
    if (sinserted) {
      ++state.buf_cache_gen;
    } else {
      sit->second.last_used_frame = state.frame_counter;
      sit->second.unchanged_frames = 0u;
    }
  }
}

void RollbackConstPoolLocked(CaptureState& state, size_t saved_const_pool) noexcept {
  state.current_d3d.const_pool.resize(saved_const_pool);
  if (static_cast<size_t>(state.last_vs_const_offset) +
          static_cast<size_t>(state.last_vs_const_floats) >
      saved_const_pool) {
    state.last_vs_const_floats = 0u;
    state.last_vs_const_offset = 0u;
    state.last_vs_const_layout_hash = 0u;
  }
  if (static_cast<size_t>(state.last_ps_const_offset) +
          static_cast<size_t>(state.last_ps_const_floats) >
      saved_const_pool) {
    state.last_ps_const_floats = 0u;
    state.last_ps_const_offset = 0u;
    state.last_ps_const_layout_hash = 0u;
  }
}

bool DescribeGuestTextureCachedLocked(CaptureState& state,
                                      const uint32_t fetch[6],
                                      DecodedTextureInfo* out_info) noexcept {
  const uint32_t h = (fetch[0] * 0x9E3779B1u) ^ (fetch[1] * 0x85EBCA77u) ^
                     (fetch[2] * 0xC2B2AE3Du) ^ (fetch[3] * 0x27D4EB2Fu) ^
                     (fetch[4] * 0x165667B1u) ^ fetch[5];
  FetchDescCacheEntry& entry = state.fetch_desc_cache[h & (kFetchDescCacheSize - 1u)];
  if (entry.valid && std::memcmp(entry.fetch, fetch, sizeof(entry.fetch)) == 0) {
    if (entry.ok && out_info != nullptr) {
      *out_info = entry.info;
    }
    return entry.ok;
  }
  DecodedTextureInfo info{};
  const bool ok = DescribeGuestTexture(fetch, &info);
  entry.valid = true;
  entry.ok = ok;
  std::memcpy(entry.fetch, fetch, sizeof(entry.fetch));
  if (ok) {
    entry.info = info;
    if (out_info != nullptr) {
      *out_info = info;
    }
  }
  return ok;
}

void DrainBackendEvictionsLocked(CaptureState& state) {
  Doa4NativeGraphicsDriver* drv = ActiveNativeDriver();
  if (drv == nullptr) {
    return;
  }
  if (drv->EvictedFeedbackGen() == state.last_evicted_feedback_gen) {
    return;
  }
  if (!drv->DrainEvictedFeedback(state.last_evicted_feedback_gen, state.evicted_tex_scratch,
                                 state.evicted_vb_scratch, state.evicted_ib_scratch)) {
    return;
  }
  for (uint64_t key : state.evicted_tex_scratch) {
    EraseTexKeyLocked(state, key);
  }
  if (!state.evicted_vb_scratch.empty()) {
    std::unordered_set<uint64_t> affected_base_keys;
    for (uint64_t key : state.evicted_vb_scratch) {
      if (auto it = state.uploaded_vb_keys.find(key); it != state.uploaded_vb_keys.end()) {
        affected_base_keys.insert(it->second.base_key);
        EraseVbKeyIterLocked(state, it);
      }
    }
    if (!affected_base_keys.empty() && !state.active_vb_version.empty()) {
      for (const auto& [k, span] : state.uploaded_vb_keys) {
        (void)k;
        affected_base_keys.erase(span.base_key);
        if (affected_base_keys.empty()) {
          break;
        }
      }
      for (uint64_t base_key : affected_base_keys) {
        if (state.active_vb_version.erase(base_key) > 0u) {
          ++state.buf_cache_gen;
        }
      }
    }
  }
  if (!state.evicted_ib_scratch.empty()) {
    std::unordered_set<uint64_t> affected_base_keys;
    for (uint64_t key : state.evicted_ib_scratch) {
      if (auto it = state.uploaded_ib_keys.find(key); it != state.uploaded_ib_keys.end()) {
        affected_base_keys.insert(it->second.base_key);
        EraseIbKeyIterLocked(state, it);
      }
    }
    if (!affected_base_keys.empty() && !state.active_ib_version.empty()) {
      for (const auto& [k, entry] : state.uploaded_ib_keys) {
        (void)k;
        affected_base_keys.erase(entry.base_key);
        if (affected_base_keys.empty()) {
          break;
        }
      }
      for (uint64_t base_key : affected_base_keys) {
        if (state.active_ib_version.erase(base_key) > 0u) {
          ++state.buf_cache_gen;
        }
      }
    }
  }
}

void LoadClearColor(uint8_t* base, uint32_t color_addr, float out_color[4]) noexcept {
  if (base != nullptr && color_addr != 0u) {
    const uint8_t* color_ptr = rex::memory::GuestPtr(base, color_addr);
    for (uint32_t i = 0u; i < 4u; ++i) {
      out_color[i] = LoadBeF32(color_ptr + i * 4u);
    }
  } else {
    out_color[0] = 0.0f;
    out_color[1] = 0.0f;
    out_color[2] = 0.0f;
    out_color[3] = 0.0f;
  }
}

Known2DShaders ReadKnown2DShaders(uint8_t* base) noexcept {
  Known2DShaders known{};
  known.yuv_vs = LoadBeU32(rex::memory::GuestPtr(base, kGlobalYuvHandles + 0u));
  known.yuv_ps1 = LoadBeU32(rex::memory::GuestPtr(base, kGlobalYuvHandles + 8u));
  known.yuv_ps2 = LoadBeU32(rex::memory::GuestPtr(base, kGlobalYuvHandles + 12u));
  known.blit_vs_uv0 = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitVsUv0));
  known.blit_vs_uv1 = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitVsUv1));
  known.blit_vs_uv2 = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitVsUv2));
  known.blit_ps_untextured = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitPsUntextured));
  known.blit_ps_textured = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitPsTextured));
  known.blit_ps_8bit = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitPs8Bit));
  known.blit_ps_8bit_preset2 = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitPs8BitPreset2));
  known.blit_ps_8bit_screen = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitPs8BitScreen));
  known.blit_ps_paletted = LoadBeU32(rex::memory::GuestPtr(base, kGlobalBlitPsPaletted));
  return known;
}

void ReadGuestTexDims(uint8_t* base,
                      uint32_t tex_addr,
                      uint32_t& w,
                      uint32_t& h,
                      uint32_t* out_d = nullptr,
                      uint32_t fallback_w = 0u,
                      uint32_t fallback_h = 0u) noexcept {
  const uint32_t fetch_size =
      LoadBeU32(rex::memory::GuestPtr(base, tex_addr + kTexFetchSizeOffset));
  const uint32_t fetch5 = LoadBeU32(rex::memory::GuestPtr(base, tex_addr + kTexFetch5Offset));
  ResolveGuestSurfaceDims(fetch_size, fetch5, fallback_w, fallback_h, w, h, out_d);
}

void UpsertPendingUploadLocked(CaptureState& state, TextureUploadCmd&& upload) {
  auto [it, inserted] =
      state.pending_upload_indices.emplace(upload.key, state.pending_uploads.size());
  if (inserted) {
    state.pending_uploads.push_back(std::move(upload));
  } else {
    state.pending_uploads[it->second] = std::move(upload);
  }
}

void UpsertPendingBufUploadLocked(CaptureState& state, BufferUploadCmd&& upload) {
  const PendingBufKey pkey{upload.key, upload.is_index};
  auto [it, inserted] =
      state.pending_buf_upload_indices.emplace(pkey, state.pending_buf_uploads.size());
  if (inserted) {
    state.pending_buf_uploads.push_back(std::move(upload));
  } else {
    state.pending_buf_uploads[it->second] = std::move(upload);
  }
}

uint32_t ReadTexBaseFlush(CaptureState& state,
                          uint8_t* base,
                          uint32_t tex_addr,
                          uint32_t slot,
                          const char* ctx) noexcept {
  static_assert((kTexBaseFlushOffset & 3u) == 0u);
  if ((tex_addr & 3u) == 0u &&
      tex_addr <= std::numeric_limits<uint32_t>::max() - (kTexBaseFlushOffset + 3u)) {
    const uint32_t read_addr = tex_addr + kTexBaseFlushOffset;
    const uint32_t page_idx = read_addr >> GuestPageValidationCache::kPageShift;
    const uint64_t epoch = CaptureProtectEpoch();
    if (epoch != 0u && state.page_validation_cache.IsPageValid(page_idx, epoch)) {
      state.telemetry.page_cache_hits += 1u;
      return LoadBeU32(rex::memory::GuestPtr(base, read_addr));
    }
    if (epoch == 0u) {
      state.telemetry.page_cache_uncacheable += 1u;
    } else {
      state.telemetry.page_cache_misses += 1u;
    }
    if (doa4::sdk::IsGuestMapped(read_addr, 4u, false)) {
      if (epoch != 0u) {
        state.page_validation_cache.MarkPageValid(page_idx, epoch);
      }
      return LoadBeU32(rex::memory::GuestPtr(base, read_addr));
    }
  }
  static std::atomic<uint32_t> s_bad_tex_ptr_logs{0u};
  if (s_bad_tex_ptr_logs.fetch_add(1u, std::memory_order_relaxed) < kMaxCaptureTexFailLogs) {
    REXLOG_WARN(
        "[doa4][NATIVE] unmapped/unaligned tex_addr=0x{:08X} at {} slot={}; skipping base_flush read",
        tex_addr, ctx, slot);
  }
  return kTexBaseFlushCleanValue;
}

bool ExtractExecFields(const rex::xenos::ucode::ControlFlowInstruction& cf,
                       uint32_t& out_addr,
                       uint32_t& out_count,
                       uint32_t& out_seq) noexcept {
  using rex::xenos::ucode::ControlFlowOpcode;
  const ControlFlowOpcode op = cf.GetOpcode();
  if (!rex::xenos::ucode::IsControlFlowOpcodeExec(op)) {
    return false;
  }
  if (op == ControlFlowOpcode::kExec || op == ControlFlowOpcode::kExecEnd) {
    out_addr = cf.exec.GetAddress();
    out_count = cf.exec.GetCount();
    out_seq = cf.exec.GetSequence();
  } else if (op == ControlFlowOpcode::kCondExecPred || op == ControlFlowOpcode::kCondExecPredEnd) {
    out_addr = cf.cond_exec_pred.GetAddress();
    out_count = cf.cond_exec_pred.GetCount();
    out_seq = cf.cond_exec_pred.GetSequence();
  } else {
    out_addr = cf.cond_exec.GetAddress();
    out_count = cf.cond_exec.GetCount();
    out_seq = cf.cond_exec.GetSequence();
  }
  return true;
}

ShaderUsageSummary BuildShaderUsageSummary(const ParsedGuestShader& parsed) noexcept {
  using rex::xenos::ucode::ControlFlowInstruction;
  using rex::xenos::ucode::ControlFlowOpcode;
  using rex::xenos::ucode::FetchInstruction;
  using rex::xenos::ucode::FetchOpcode;
  using rex::xenos::ucode::TextureFetchInstruction;
  using rex::xenos::ucode::VertexFetchInstruction;

  ShaderUsageSummary summary{};
  summary.is_vs = (parsed.stage == XenosShaderStage::kVertex);
  summary.has_vfetch_patches = !parsed.vfetch_patches.empty();
  const uint32_t dword_count = static_cast<uint32_t>(parsed.host_ucode_dwords.size());
  const uint32_t full_vec4 =
      ComputeShaderConstVec4Count(parsed.host_ucode_dwords.data(), dword_count);
  summary.const_vec4_count = static_cast<uint16_t>(full_vec4);
  XenosConstSlotMap const_map =
      ComputeShaderConstSlotMap(parsed.host_ucode_dwords.data(), dword_count);
  // Mirror HLSL/GLSL translators' exact compaction gate so capture & backend share identical layout.
  if (const_map.compacted && const_map.packed_vec4_count < full_vec4) {
    summary.const_compacted = true;
    summary.packed_vec4_count = static_cast<uint16_t>(const_map.packed_vec4_count);
    summary.const_ranges = std::move(const_map.ranges);
    summary.const_ranges_hash = HashConstSlotRanges(summary.const_ranges);
  }
  summary.sq_program_cntl = parsed.sq_program_cntl;
  summary.sq_context_misc = parsed.sq_context_misc;

  const uint32_t total_triples = static_cast<uint32_t>(parsed.host_ucode_dwords.size() / 3u);
  uint32_t cf_bound = total_triples;
  for (uint32_t i = 0u; i < cf_bound; ++i) {
    ControlFlowInstruction ab[2]{};
    rex::xenos::ucode::UnpackControlFlowInstructions(
        parsed.host_ucode_dwords.data() + static_cast<size_t>(i) * 3u, ab);
    for (uint32_t j = 0u; j < 2u; ++j) {
      uint32_t exec_addr = 0u;
      uint32_t exec_count = 0u;
      uint32_t seq = 0u;
      if (ExtractExecFields(ab[j], exec_addr, exec_count, seq) && exec_count > 0u) {
        cf_bound = std::min(cf_bound, exec_addr);
      }
    }
  }

  for (uint32_t i = 0u; i < cf_bound; ++i) {
    ControlFlowInstruction ab[2]{};
    rex::xenos::ucode::UnpackControlFlowInstructions(
        parsed.host_ucode_dwords.data() + static_cast<size_t>(i) * 3u, ab);
    for (uint32_t j = 0u; j < 2u; ++j) {
      const ControlFlowOpcode cf_op = ab[j].GetOpcode();
      if (cf_op == ControlFlowOpcode::kCondExec || cf_op == ControlFlowOpcode::kCondExecEnd ||
          cf_op == ControlFlowOpcode::kCondExecPredClean ||
          cf_op == ControlFlowOpcode::kCondExecPredCleanEnd ||
          (cf_op == ControlFlowOpcode::kCondJmp && !ab[j].cond_jmp.IsPredicated()) ||
          (cf_op == ControlFlowOpcode::kCondCall && !ab[j].cond_call.IsPredicated())) {
        summary.uses_bools = true;
      }
      if (cf_op == ControlFlowOpcode::kLoopStart || cf_op == ControlFlowOpcode::kLoopEnd) {
        summary.uses_loops = true;
      }
      uint32_t exec_addr = 0u;
      uint32_t exec_count = 0u;
      uint32_t seq = 0u;
      if (!ExtractExecFields(ab[j], exec_addr, exec_count, seq)) {
        continue;
      }
      for (uint32_t k = 0u; k < exec_count; ++k, seq >>= 2u) {
        if ((seq & 1u) == 0u) {
          continue;
        }
        const uint32_t instr_idx = exec_addr + k;
        if (instr_idx >= total_triples) {
          break;
        }
        const uint32_t* ptr = parsed.host_ucode_dwords.data() + static_cast<size_t>(instr_idx) * 3u;
        FetchInstruction fop{};
        std::memcpy(&fop, ptr, sizeof(fop));
        if (fop.GetOpcode() == FetchOpcode::kVertexFetch) {
          const VertexFetchInstruction& vop = fop.GetVertexFetch();
          if (!vop.IsMiniFetch()) {
            const uint32_t vf_slot = vop.GetFetchConstantIndex();
            if (vf_slot >= kVertexFetchSlotBase &&
                vf_slot < kVertexFetchSlotBase + kVertexFetchSlotCount) {
              summary.used_vf_mask |= (1u << (vf_slot - kVertexFetchSlotBase));
            }
          }
        } else {
          const TextureFetchInstruction& top = fop.GetTextureFetch();
          const FetchOpcode fcode = top.GetOpcode();
          if (fcode == FetchOpcode::kTextureFetch ||
              fcode == FetchOpcode::kGetTextureComputedLOD ||
              fcode == FetchOpcode::kGetTextureWeights) {
            const uint32_t tex_slot = top.GetFetchConstantIndex();
            if (tex_slot < 32u) {
              summary.used_tex_mask |= (1u << tex_slot);
            }
          }
        }
      }
    }
  }
  return summary;
}

const ShaderUsageSummary* EnsureShaderRegisteredLocked(CaptureState& state,
                                                       uint8_t* base,
                                                       uint32_t handle,
                                                       XenosShaderStage stage) {
  if (handle == 0u) {
    return nullptr;
  }
  if (auto it = state.registered_shaders.find(handle); it != state.registered_shaders.end()) {
    return &it->second;
  }
  if (base == nullptr) {
    return nullptr;
  }
  ParsedGuestShader parsed{};
  if (!ParseGuestShaderRuntimeObject(base, handle, stage, &parsed)) {
    return nullptr;
  }
  ShaderUsageSummary summary = BuildShaderUsageSummary(parsed);
  ClearShaderSummaryCacheLocked(state);
  auto [ins_it, inserted] = state.registered_shaders.insert_or_assign(handle, std::move(summary));
  (void)inserted;
  if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver()) {
    drv->RegisterGuestShader(handle, std::move(parsed));
  }
  return &ins_it->second;
}

void RegisterShaderBlob(uint8_t* base,
                        uint32_t blob_addr,
                        uint32_t handle,
                        XenosShaderStage expected_stage) {
  if (base == nullptr || blob_addr == 0u || handle == 0u) {
    return;
  }
  const uint8_t* blob = GuestConstPtr(base, blob_addr);
  if (blob == nullptr) {
    return;
  }
  const uint32_t header_size = LoadBeU32(blob + 0x04u);
  const uint32_t microcode_size = LoadBeU32(blob + 0x08u);
  if (header_size < kMinShaderContainerHeaderBytes ||
      header_size > kMaxShaderContainerSectionBytes || microcode_size == 0u ||
      microcode_size > kMaxShaderContainerSectionBytes) {
    return;
  }
  const size_t max_bytes = static_cast<size_t>(header_size) + static_cast<size_t>(microcode_size);
  ParsedGuestShader parsed{};
  if (!ParseGuestShaderContainer(blob, max_bytes, &parsed) || parsed.stage != expected_stage) {
    return;
  }
  ShaderUsageSummary summary = BuildShaderUsageSummary(parsed);
  {
    CaptureState& state = GetState();
    std::lock_guard<std::mutex> lock(state.mutex);
    ClearShaderSummaryCacheLocked(state);
    state.registered_shaders.insert_or_assign(handle, std::move(summary));
  }
  if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver()) {
    drv->RegisterGuestShader(handle, std::move(parsed));
  }
}

bool DecodeGuestTextureTimedLocked(CaptureState& state,
                                   const uint32_t fetch[6],
                                   const uint8_t* phys_data,
                                   size_t phys_size,
                                   TextureUploadCmd* out_upload,
                                   DecodedTextureInfo* out_info) {
  const auto t0 = std::chrono::steady_clock::now();
  const bool ok = DecodeGuestTextureMip0(fetch, phys_data, phys_size, out_upload, out_info);
  const auto dt = std::chrono::duration_cast<std::chrono::microseconds>(
                      std::chrono::steady_clock::now() - t0)
                      .count();
  if (dt > 0) {
    const uint64_t us = static_cast<uint64_t>(dt);
    state.telemetry.untile_us_total += us;
    state.cur_frame_untile_us += us;
  }
  if (ok) {
    state.cur_frame_tex_uploads += 1u;
  }
  return ok;
}

void InvalidatePhysSpanLocked(CaptureState& state, uint32_t phys_start, uint32_t byte_size) {
  DrainBackendEvictionsLocked(state);
  if (byte_size == 0u || phys_start >= kPhysicalMemWindowBytes) {
    return;
  }
  const uint64_t s = static_cast<uint64_t>(phys_start);
  const uint64_t e = std::min<uint64_t>(s + static_cast<uint64_t>(byte_size),
                                        static_cast<uint64_t>(kPhysicalMemWindowBytes));
  if (e <= s) {
    return;
  }
  const uint32_t start = static_cast<uint32_t>(s);
  const uint32_t end = static_cast<uint32_t>(e);
  if (!state.frame_streaming_vb_slices.empty()) {
    for (auto it = state.frame_streaming_vb_slices.begin();
         it != state.frame_streaming_vb_slices.end();) {
      const uint64_t sl_start = static_cast<uint64_t>(it->first.phys);
      const uint64_t sl_end = sl_start + static_cast<uint64_t>(it->first.byte_size);
      if (sl_start < e && sl_end > s) {
        if (auto sit = state.streaming_vb_phys.find(it->first.phys);
            sit != state.streaming_vb_phys.end()) {
          sit->second.unchanged_frames = 0u;
        }
        it = state.frame_streaming_vb_slices.erase(it);
      } else {
        ++it;
      }
    }
  }
  if (!state.frame_streaming_ib_slices.empty()) {
    for (auto it = state.frame_streaming_ib_slices.begin();
         it != state.frame_streaming_ib_slices.end();) {
      const uint64_t idx_bytes = (it->first.flags & 1u) != 0u ? 4ull : 2ull;
      const uint64_t sl_start = static_cast<uint64_t>(it->first.phys) +
                                static_cast<uint64_t>(it->first.start_index) * idx_bytes;
      const uint64_t sl_end =
          sl_start + static_cast<uint64_t>(it->first.index_count) * idx_bytes;
      if (sl_start < e && sl_end > s) {
        if (auto sit = state.streaming_ib_phys.find(it->first.phys);
            sit != state.streaming_ib_phys.end()) {
          sit->second.unchanged_frames = 0u;
        }
        it = state.frame_streaming_ib_slices.erase(it);
      } else {
        ++it;
      }
    }
  }
  state.dirty_tex_phys_scratch.clear();
  if (state.tex_span_mask.Overlaps(start, end)) {
    for (auto it = state.uploaded_tex_keys.begin(); it != state.uploaded_tex_keys.end();) {
      const bool base_overlap = it->second.start < end && it->second.end > start;
      const bool mip_overlap =
          it->second.mip_end > it->second.mip_start &&
          it->second.mip_start < end && it->second.mip_end > start;
      if (base_overlap || mip_overlap) {
        state.telemetry.dirty_tex_count += 1u;
        const uint32_t evict_phys =
            (it->second.phys_base != 0u) ? it->second.phys_base : it->second.mip_phys_base;
        if (evict_phys != 0u) {
          state.dirty_tex_phys_scratch.push_back(evict_phys);
        }
        it = EraseTexKeyIterLocked(state, it);
      } else {
        ++it;
      }
    }
    SortAndUniqueU32(state.dirty_tex_phys_scratch);
    for (uint32_t phys_base : state.dirty_tex_phys_scratch) {
      if (state.frame_referenced_tex_phys.contains(phys_base) ||
          state.pending_post_evict_tex_phys.contains(phys_base)) {
        state.pending_post_evict_tex_phys.insert(phys_base);
      } else {
        EraseEntriesForTexPhysLocked(state, phys_base);
        ErasePendingTexUploadsForPhysLocked(state, phys_base);
        state.pending_evictions.push_back(
            EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, phys_base, true});
      }
    }
  }

  state.pre_evict_vb_phys_scratch.clear();
  state.dirty_small_vb_phys_scratch.clear();
  if (state.vb_span_mask.Overlaps(start, end)) {
    for (auto it = state.uploaded_vb_keys.begin(); it != state.uploaded_vb_keys.end();) {
      if (it->second.start < end && it->second.end > start) {
        const uint64_t key = it->first;
        const uint32_t phys_base = it->second.phys_base;
        const uint64_t base_key = it->second.base_key;
        const uint32_t vb_bytes =
            (it->second.end > it->second.start) ? (it->second.end - it->second.start) : 0u;
        if (vb_bytes > state.telemetry.max_dirty_vb_bytes) {
          state.telemetry.max_dirty_vb_bytes = vb_bytes;
        }
        if (vb_bytes > kMaxStreamingVbBytes) {
          state.telemetry.dirty_vb_over_cap_count += 1u;
        } else if (phys_base != 0u && vb_bytes > 0u) {
          state.dirty_small_vb_phys_scratch.push_back(phys_base);
        }
        const bool key_ref = (it->second.last_ref_epoch == state.ref_epoch);
        const bool referenced = key_ref ||
                                (phys_base != 0u &&
                                 (state.frame_referenced_vb_phys.contains(phys_base) ||
                                  state.pending_post_evict_vb_phys.contains(phys_base)));
        if (referenced) {
          // Preserve any upload already referenced this frame by versioning the next upload
          // and scheduling a post-render eviction so temporary versions never leak in vb_cache_.
          if (key_ref || HasPendingBufUploadLocked(state, key, false)) {
            state.active_vb_version[base_key] =
                ActiveBufVersion{phys_base, state.next_buf_version++};
            ++state.buf_cache_gen;
          }
          if (phys_base != 0u) {
            state.pending_post_evict_vb_phys.insert(phys_base);
          }
        } else if (phys_base != 0u) {
          state.pre_evict_vb_phys_scratch.push_back(phys_base);
        }
        it = EraseVbKeyIterLocked(state, it);
      } else {
        ++it;
      }
    }
  }
  if (!state.recent_soft_evicted_vbs.empty()) {
    for (auto it = state.recent_soft_evicted_vbs.begin();
         it != state.recent_soft_evicted_vbs.end();) {
      if (state.frame_counter > it->second.evicted_frame + kSoftEvictedTtlFrames) {
        it = state.recent_soft_evicted_vbs.erase(it);
      } else if (it->second.start < end && it->second.end > start) {
        state.dirty_small_vb_phys_scratch.push_back(it->first);
        it = state.recent_soft_evicted_vbs.erase(it);
      } else {
        ++it;
      }
    }
  }
  SortAndUniqueU32(state.dirty_small_vb_phys_scratch);
  for (uint32_t phys_base : state.dirty_small_vb_phys_scratch) {
    RecordVbDirtyAndMaybePromoteLocked(state, phys_base);
  }
  SortAndUniqueU32(state.pre_evict_vb_phys_scratch);
  for (uint32_t phys_base : state.pre_evict_vb_phys_scratch) {
    EraseEntriesForVbPhysLocked(state, phys_base);
    EraseEntriesForPhys(state.active_vb_version, phys_base, &state);
    ErasePendingBufUploadsForPhysLocked(state, phys_base, false);
    state.pending_evictions.push_back(
        EvictResourceCmd{EvictResourceCmd::Kind::kVertexBufPhys, phys_base, true});
  }

  state.pre_evict_ib_phys_scratch.clear();
  state.dirty_small_ib_phys_scratch.clear();
  if (state.ib_span_mask.Overlaps(start, end)) {
    for (auto it = state.uploaded_ib_keys.begin(); it != state.uploaded_ib_keys.end();) {
      if (it->second.start < end && it->second.end > start) {
        state.telemetry.dirty_ib_count += 1u;
        const uint64_t key = it->first;
        const uint32_t phys_base = it->second.phys_base;
        const uint64_t base_key = it->second.base_key;
        const uint32_t ib_bytes =
            (it->second.end > it->second.start) ? (it->second.end - it->second.start) : 0u;
        if (phys_base != 0u && ib_bytes > 0u && ib_bytes <= kMaxStreamingIbBytes) {
          state.dirty_small_ib_phys_scratch.push_back(phys_base);
        }
        const bool key_ref = (it->second.last_ref_epoch == state.ref_epoch);
        const bool referenced = key_ref ||
                                (phys_base != 0u &&
                                 (state.frame_referenced_ib_phys.contains(phys_base) ||
                                  state.pending_post_evict_ib_phys.contains(phys_base)));
        if (referenced) {
          if (key_ref || HasPendingBufUploadLocked(state, key, true)) {
            state.active_ib_version[base_key] =
                ActiveBufVersion{phys_base, state.next_buf_version++};
            ++state.buf_cache_gen;
          }
          if (phys_base != 0u) {
            state.pending_post_evict_ib_phys.insert(phys_base);
          }
        } else if (phys_base != 0u) {
          state.pre_evict_ib_phys_scratch.push_back(phys_base);
        }
        it = EraseIbKeyIterLocked(state, it);
      } else {
        ++it;
      }
    }
  }
  if (!state.recent_soft_evicted_ibs.empty()) {
    for (auto it = state.recent_soft_evicted_ibs.begin();
         it != state.recent_soft_evicted_ibs.end();) {
      if (state.frame_counter > it->second.evicted_frame + kSoftEvictedTtlFrames) {
        it = state.recent_soft_evicted_ibs.erase(it);
      } else if (it->second.start < end && it->second.end > start) {
        state.dirty_small_ib_phys_scratch.push_back(it->first);
        it = state.recent_soft_evicted_ibs.erase(it);
      } else {
        ++it;
      }
    }
  }
  SortAndUniqueU32(state.dirty_small_ib_phys_scratch);
  for (uint32_t phys_base : state.dirty_small_ib_phys_scratch) {
    RecordIbDirtyAndMaybePromoteLocked(state, phys_base);
  }
  SortAndUniqueU32(state.pre_evict_ib_phys_scratch);
  for (uint32_t phys_base : state.pre_evict_ib_phys_scratch) {
    EraseEntriesForIbPhysLocked(state, phys_base);
    EraseEntriesForPhys(state.active_ib_version, phys_base, &state);
    ErasePendingBufUploadsForPhysLocked(state, phys_base, true);
    state.pending_evictions.push_back(
        EvictResourceCmd{EvictResourceCmd::Kind::kIndexBufPhys, phys_base, true});
  }
}

void InvalidateIbByPhysLocked(CaptureState& state, uint32_t phys_base) {
  DrainBackendEvictionsLocked(state);
  if (auto sit = state.streaming_ib_phys.find(phys_base); sit != state.streaming_ib_phys.end()) {
    sit->second.unchanged_frames = 0u;
  }
  if (!state.frame_streaming_ib_slices.empty()) {
    for (auto it = state.frame_streaming_ib_slices.begin();
         it != state.frame_streaming_ib_slices.end();) {
      if (it->first.phys == phys_base) {
        it = state.frame_streaming_ib_slices.erase(it);
      } else {
        ++it;
      }
    }
  }
  bool erased_any = false;
  bool any_small_ib = false;
  const bool referenced = phys_base != 0u &&
                          (state.frame_referenced_ib_phys.contains(phys_base) ||
                           state.pending_post_evict_ib_phys.contains(phys_base));
  if (!state.ib_span_mask.Empty()) {
    for (auto it = state.uploaded_ib_keys.begin(); it != state.uploaded_ib_keys.end();) {
      if (it->second.phys_base == phys_base) {
        erased_any = true;
        state.telemetry.dirty_ib_count += 1u;
        const uint64_t key = it->first;
        const uint64_t base_key = it->second.base_key;
        const uint32_t ib_bytes =
            (it->second.end > it->second.start) ? (it->second.end - it->second.start) : 0u;
        if (ib_bytes > 0u && ib_bytes <= kMaxStreamingIbBytes) {
          any_small_ib = true;
        }
        if (referenced) {
          if (it->second.last_ref_epoch == state.ref_epoch ||
              HasPendingBufUploadLocked(state, key, true)) {
            state.active_ib_version[base_key] =
                ActiveBufVersion{phys_base, state.next_buf_version++};
            ++state.buf_cache_gen;
          }
        }
        it = EraseIbKeyIterLocked(state, it);
      } else {
        ++it;
      }
    }
  }
  if (phys_base != 0u) {
    if (auto it = state.recent_soft_evicted_ibs.find(phys_base);
        it != state.recent_soft_evicted_ibs.end()) {
      if (state.frame_counter <= it->second.evicted_frame + kSoftEvictedTtlFrames) {
        any_small_ib = true;
      }
      state.recent_soft_evicted_ibs.erase(it);
    }
  }
  if (any_small_ib && phys_base != 0u) {
    RecordIbDirtyAndMaybePromoteLocked(state, phys_base);
  }
  if (!erased_any || phys_base == 0u) {
    return;
  }
  if (referenced) {
    state.pending_post_evict_ib_phys.insert(phys_base);
  } else {
    EraseEntriesForPhys(state.active_ib_version, phys_base, &state);
    ErasePendingBufUploadsForPhysLocked(state, phys_base, true);
    state.pending_evictions.push_back(
        EvictResourceCmd{EvictResourceCmd::Kind::kIndexBufPhys, phys_base, true});
  }
}

void ApplyDirtyWatchRangesLocked(CaptureState& state,
                                 const std::vector<std::pair<uint32_t, uint32_t>>& dirty_ranges,
                                 bool allow_stream_promotion) {
  state.dirty_tex_phys_scratch.clear();
  if (AnyRangeOverlapsMask(state.tex_span_mask, dirty_ranges)) {
    for (auto it = state.uploaded_tex_keys.begin(); it != state.uploaded_tex_keys.end();) {
      const bool base_dirty = PhysicalDirtyPageTracker::RangesOverlapAny(
          it->second.start, it->second.end, dirty_ranges);
      const bool mip_dirty =
          (it->second.mip_end > it->second.mip_start) &&
          PhysicalDirtyPageTracker::RangesOverlapAny(it->second.mip_start, it->second.mip_end,
                                                     dirty_ranges);
      if (base_dirty || mip_dirty) {
        state.telemetry.dirty_tex_count += 1u;
        const uint32_t evict_phys =
            (it->second.phys_base != 0u) ? it->second.phys_base : it->second.mip_phys_base;
        if (evict_phys != 0u) {
          state.dirty_tex_phys_scratch.push_back(evict_phys);
        }
        it = EraseTexKeyIterLocked(state, it);
      } else {
        ++it;
      }
    }
    SortAndUniqueU32(state.dirty_tex_phys_scratch);
    for (uint32_t phys_base : state.dirty_tex_phys_scratch) {
      if (state.frame_referenced_tex_phys.contains(phys_base) ||
          state.pending_post_evict_tex_phys.contains(phys_base)) {
        state.pending_post_evict_tex_phys.insert(phys_base);
      } else {
        EraseEntriesForTexPhysLocked(state, phys_base);
        ErasePendingTexUploadsForPhysLocked(state, phys_base);
        state.pending_evictions.push_back(
            EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, phys_base, true});
      }
    }
  }

  state.pre_evict_vb_phys_scratch.clear();
  state.dirty_small_vb_phys_scratch.clear();
  if (AnyRangeOverlapsMask(state.vb_span_mask, dirty_ranges)) {
    for (auto it = state.uploaded_vb_keys.begin(); it != state.uploaded_vb_keys.end();) {
      if (PhysicalDirtyPageTracker::RangesOverlapAny(it->second.start, it->second.end,
                                                     dirty_ranges)) {
        const uint64_t key = it->first;
        const uint32_t phys_base = it->second.phys_base;
        const uint64_t base_key = it->second.base_key;
        const uint32_t vb_bytes =
            (it->second.end > it->second.start) ? (it->second.end - it->second.start) : 0u;
        if (vb_bytes > state.telemetry.max_dirty_vb_bytes) {
          state.telemetry.max_dirty_vb_bytes = vb_bytes;
        }
        if (vb_bytes > kMaxStreamingVbBytes) {
          state.telemetry.dirty_vb_over_cap_count += 1u;
        } else if (phys_base != 0u && vb_bytes > 0u) {
          if (allow_stream_promotion) {
            state.dirty_small_vb_phys_scratch.push_back(phys_base);
          } else {
            auto [rit, rinserted] = state.recent_soft_evicted_vbs.emplace(
                phys_base, SoftEvictedSpan{it->second.start, it->second.end, state.frame_counter});
            if (!rinserted) {
              rit->second.start = std::min(rit->second.start, it->second.start);
              rit->second.end = std::max(rit->second.end, it->second.end);
              rit->second.evicted_frame = state.frame_counter;
            }
          }
        }
        const bool key_ref = (it->second.last_ref_epoch == state.ref_epoch);
        const bool referenced = key_ref ||
                                (phys_base != 0u &&
                                 (state.frame_referenced_vb_phys.contains(phys_base) ||
                                  state.pending_post_evict_vb_phys.contains(phys_base)));
        if (referenced) {
          if (key_ref || HasPendingBufUploadLocked(state, key, false)) {
            state.active_vb_version[base_key] =
                ActiveBufVersion{phys_base, state.next_buf_version++};
            ++state.buf_cache_gen;
          }
          if (phys_base != 0u) {
            state.pending_post_evict_vb_phys.insert(phys_base);
          }
        } else if (phys_base != 0u) {
          state.pre_evict_vb_phys_scratch.push_back(phys_base);
        }
        it = EraseVbKeyIterLocked(state, it);
      } else {
        ++it;
      }
    }
  }
  if (allow_stream_promotion && !state.recent_soft_evicted_vbs.empty()) {
    for (auto it = state.recent_soft_evicted_vbs.begin();
         it != state.recent_soft_evicted_vbs.end();) {
      if (state.frame_counter > it->second.evicted_frame + kSoftEvictedTtlFrames) {
        it = state.recent_soft_evicted_vbs.erase(it);
      } else if (PhysicalDirtyPageTracker::RangesOverlapAny(it->second.start, it->second.end,
                                                            dirty_ranges)) {
        state.dirty_small_vb_phys_scratch.push_back(it->first);
        it = state.recent_soft_evicted_vbs.erase(it);
      } else {
        ++it;
      }
    }
  }
  SortAndUniqueU32(state.dirty_small_vb_phys_scratch);
  for (uint32_t phys_base : state.dirty_small_vb_phys_scratch) {
    RecordVbDirtyAndMaybePromoteLocked(state, phys_base);
  }
  SortAndUniqueU32(state.pre_evict_vb_phys_scratch);
  for (uint32_t phys_base : state.pre_evict_vb_phys_scratch) {
    EraseEntriesForVbPhysLocked(state, phys_base);
    EraseEntriesForPhys(state.active_vb_version, phys_base, &state);
    ErasePendingBufUploadsForPhysLocked(state, phys_base, false);
    state.pending_evictions.push_back(
        EvictResourceCmd{EvictResourceCmd::Kind::kVertexBufPhys, phys_base, true});
  }

  state.pre_evict_ib_phys_scratch.clear();
  state.dirty_small_ib_phys_scratch.clear();
  if (AnyRangeOverlapsMask(state.ib_span_mask, dirty_ranges)) {
    for (auto it = state.uploaded_ib_keys.begin(); it != state.uploaded_ib_keys.end();) {
      if (PhysicalDirtyPageTracker::RangesOverlapAny(it->second.start, it->second.end,
                                                     dirty_ranges)) {
        state.telemetry.dirty_ib_count += 1u;
        const uint64_t key = it->first;
        const uint32_t phys_base = it->second.phys_base;
        const uint64_t base_key = it->second.base_key;
        const uint32_t ib_bytes =
            (it->second.end > it->second.start) ? (it->second.end - it->second.start) : 0u;
        if (phys_base != 0u && ib_bytes > 0u && ib_bytes <= kMaxStreamingIbBytes) {
          if (allow_stream_promotion) {
            state.dirty_small_ib_phys_scratch.push_back(phys_base);
          } else {
            auto [rit, rinserted] = state.recent_soft_evicted_ibs.emplace(
                phys_base, SoftEvictedSpan{it->second.start, it->second.end, state.frame_counter});
            if (!rinserted) {
              rit->second.start = std::min(rit->second.start, it->second.start);
              rit->second.end = std::max(rit->second.end, it->second.end);
              rit->second.evicted_frame = state.frame_counter;
            }
          }
        }
        const bool key_ref = (it->second.last_ref_epoch == state.ref_epoch);
        const bool referenced = key_ref ||
                                (phys_base != 0u &&
                                 (state.frame_referenced_ib_phys.contains(phys_base) ||
                                  state.pending_post_evict_ib_phys.contains(phys_base)));
        if (referenced) {
          if (key_ref || HasPendingBufUploadLocked(state, key, true)) {
            state.active_ib_version[base_key] =
                ActiveBufVersion{phys_base, state.next_buf_version++};
            ++state.buf_cache_gen;
          }
          if (phys_base != 0u) {
            state.pending_post_evict_ib_phys.insert(phys_base);
          }
        } else if (phys_base != 0u) {
          state.pre_evict_ib_phys_scratch.push_back(phys_base);
        }
        it = EraseIbKeyIterLocked(state, it);
      } else {
        ++it;
      }
    }
  }
  if (allow_stream_promotion && !state.recent_soft_evicted_ibs.empty()) {
    for (auto it = state.recent_soft_evicted_ibs.begin();
         it != state.recent_soft_evicted_ibs.end();) {
      if (state.frame_counter > it->second.evicted_frame + kSoftEvictedTtlFrames) {
        it = state.recent_soft_evicted_ibs.erase(it);
      } else if (PhysicalDirtyPageTracker::RangesOverlapAny(it->second.start, it->second.end,
                                                            dirty_ranges)) {
        state.dirty_small_ib_phys_scratch.push_back(it->first);
        it = state.recent_soft_evicted_ibs.erase(it);
      } else {
        ++it;
      }
    }
  }
  SortAndUniqueU32(state.dirty_small_ib_phys_scratch);
  for (uint32_t phys_base : state.dirty_small_ib_phys_scratch) {
    RecordIbDirtyAndMaybePromoteLocked(state, phys_base);
  }
  SortAndUniqueU32(state.pre_evict_ib_phys_scratch);
  for (uint32_t phys_base : state.pre_evict_ib_phys_scratch) {
    EraseEntriesForIbPhysLocked(state, phys_base);
    EraseEntriesForPhys(state.active_ib_version, phys_base, &state);
    ErasePendingBufUploadsForPhysLocked(state, phys_base, true);
    state.pending_evictions.push_back(
        EvictResourceCmd{EvictResourceCmd::Kind::kIndexBufPhys, phys_base, true});
  }
}

void DrainPhysicalWriteWatchesLocked(CaptureState& state) {
  DrainBackendEvictionsLocked(state);
  Doa4NativeGraphicsDriver* drv = ActiveNativeDriver();
  if (drv == nullptr) {
    return;
  }
  PhysicalDirtyPageTracker& tracker = drv->WriteTracker();
  const bool check_dirty = tracker.DirtyGen() != state.last_write_dirty_gen;
  const bool check_soft = tracker.SoftDirtyGen() != state.last_soft_dirty_gen;
  if (!check_dirty && !check_soft) {
    return;
  }
  const auto t0 = std::chrono::steady_clock::now();
  bool drained_any = false;
  if (check_dirty &&
      tracker.DrainDirtyPages(state.last_write_dirty_gen, state.dirty_watch_ranges_scratch)) {
    ApplyDirtyWatchRangesLocked(state, state.dirty_watch_ranges_scratch, true);
    drained_any = true;
  }
  if (tracker.SoftDirtyGen() != state.last_soft_dirty_gen &&
      tracker.DrainSoftDirtyPages(state.last_soft_dirty_gen, state.dirty_watch_ranges_scratch)) {
    ApplyDirtyWatchRangesLocked(state, state.dirty_watch_ranges_scratch, false);
    drained_any = true;
  }
  if (drained_any) {
    const auto dt = std::chrono::duration_cast<std::chrono::microseconds>(
                        std::chrono::steady_clock::now() - t0)
                        .count();
    if (dt > 0) {
      state.cur_frame_drain_us += static_cast<uint64_t>(dt);
    }
  }
}

void EmitClearLocked(CaptureState& state,
                     uint8_t* base,
                     uint32_t flags,
                     uint32_t rect_addr,
                     uint32_t color_addr,
                     float clear_z,
                     uint32_t clear_stencil) {
  ClearCmd clr{};
  clr.flags = flags;
  clr.depth = clear_z;
  clr.stencil = clear_stencil;
  LoadClearColor(base, color_addr, clr.color);
  if (rect_addr != 0u) {
    const uint8_t* rect_ptr = rex::memory::GuestPtr(base, rect_addr);
    clr.has_rect = true;
    for (uint32_t i = 0u; i < 4u; ++i) {
      clr.rect[i] = LoadBeI32(rect_ptr + i * 4u);
    }
  }
  const uint32_t clear_idx = static_cast<uint32_t>(state.current_frame.clears.size());
  state.current_frame.clears.push_back(clr);
  state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kClear, clear_idx});
}

void CaptureTexSlotLocked(CaptureState& state,
                          uint8_t* base,
                          const uint8_t* dev_ptr,
                          uint32_t guest_slot,
                          std::span<const std::byte> phys_span,
                          Draw3DTexBinding& out_tb,
                          bool drain_watches = true) {
  if (drain_watches) {
    DrainPhysicalWriteWatchesLocked(state);
  }
  const uint32_t tex_addr = LoadBeU32(dev_ptr + kDevTexturesOffset + guest_slot * 4u);
  const uint8_t* fetch_ptr =
      dev_ptr + kDevTextureFetchOffset + guest_slot * kTextureFetchStrideBytes;

  if (guest_slot < kTexSlotCount) {
    TexSlotCacheEntry& tc = state.tex_slot_cache[guest_slot];
    if (tc.cache_gen == state.tex_binding_cache_gen && tc.tex_addr == tex_addr &&
        std::memcmp(tc.raw_fetch_be, fetch_ptr, kTextureFetchStrideBytes) == 0) {
      bool still_clean = true;
      if (tc.binding.tex_key != 0u) {
        still_clean =
            (ReadTexBaseFlush(state, base, tex_addr, guest_slot, "3d") == kTexBaseFlushCleanValue);
      }
      if (still_clean) {
        if (tc.last_ref_epoch != state.ref_epoch) {
          tc.last_ref_epoch = state.ref_epoch;
          if (tc.binding.rt_alias != 0u) {
            state.frame_referenced_rt_addrs.insert(tc.binding.rt_alias);
          } else if (tc.binding.tex_key != 0u) {
            if (auto it = state.uploaded_tex_keys.find(tc.binding.tex_key);
                it != state.uploaded_tex_keys.end()) {
              it->second.last_ref_epoch = state.ref_epoch;
            }
            if (tc.phys_base != 0u) {
              state.frame_referenced_tex_phys.insert(tc.phys_base);
            }
            if (tc.mip_phys_base != 0u) {
              state.frame_referenced_tex_phys.insert(tc.mip_phys_base);
            }
          }
        }
        out_tb = tc.binding;
        return;
      }
    }
  }

  out_tb = Draw3DTexBinding{};
  uint32_t fetch[6] = {};
  for (uint32_t d = 0u; d < 6u; ++d) {
    fetch[d] = LoadBeU32(fetch_ptr + d * 4u);
  }
  out_tb.border_color = static_cast<uint8_t>(fetch[5] & 3u);
  out_tb.lod_bias =
      static_cast<float>(static_cast<int32_t>(fetch[4] << 10u) >> 22) * (1.0f / 32.0f);
  out_tb.exp_adjust_scale = DecodeTextureExpAdjustScale(fetch[3]);

  auto store_tex_slot_cache = [&](uint32_t phys_base, uint32_t mip_phys_base) noexcept {
    if (guest_slot < kTexSlotCount) {
      TexSlotCacheEntry& tc = state.tex_slot_cache[guest_slot];
      tc.cache_gen = state.tex_binding_cache_gen;
      tc.last_ref_epoch = state.ref_epoch;
      tc.tex_addr = tex_addr;
      tc.phys_base = phys_base;
      tc.mip_phys_base = mip_phys_base;
      std::memcpy(tc.raw_fetch_be, fetch_ptr, kTextureFetchStrideBytes);
      tc.binding = out_tb;
    }
  };

  if (tex_addr == 0u) {
    out_tb.sampler_key = DecodeSamplerKey(fetch[0], fetch[3], 0u, false);
    store_tex_slot_cache(0u, 0u);
    return;
  }

  uint8_t guest_swizzle[4]{};
  uint8_t guest_sign_mode[4]{};
  for (uint32_t c = 0u; c < 4u; ++c) {
    guest_swizzle[c] = DecodeSwizzleChannel(fetch[3], c);
    guest_sign_mode[c] = static_cast<uint8_t>((fetch[0] >> (2u + c * 2u)) & 3u);
  }

  if (state.depth_alias_addrs.contains(tex_addr)) {
    state.frame_referenced_rt_addrs.insert(tex_addr);
    out_tb.sampler_key = DecodeSamplerKey(fetch[0], fetch[3], 0u, false);
    out_tb.rt_alias = tex_addr;
    out_tb.is_depth_alias = true;
    out_tb.tex_key = 0u;
    ReadGuestTexDims(base, tex_addr, out_tb.dims[0], out_tb.dims[1], &out_tb.dims[2]);
    ResolveRtAliasSwizzleAndSigns(fetch[1] & 0x3Fu, out_tb.is_depth_alias, false, guest_swizzle,
                                  guest_sign_mode, out_tb.swizzle, out_tb.sign_mode,
                                  out_tb.is_unorm_signed_int);
    store_tex_slot_cache(0u, 0u);
    return;
  }
  if (auto rt_it = state.rt_alias_addrs.find(tex_addr); rt_it != state.rt_alias_addrs.end()) {
    state.frame_referenced_rt_addrs.insert(tex_addr);
    out_tb.sampler_key = DecodeSamplerKey(fetch[0], fetch[3], 0u, false);
    out_tb.rt_alias = tex_addr;
    out_tb.is_depth_alias = false;
    out_tb.tex_key = 0u;
    ReadGuestTexDims(base, tex_addr, out_tb.dims[0], out_tb.dims[1], &out_tb.dims[2]);
    ResolveRtAliasSwizzleAndSigns(fetch[1] & 0x3Fu, out_tb.is_depth_alias, rt_it->second,
                                  guest_swizzle, guest_sign_mode, out_tb.swizzle, out_tb.sign_mode,
                                  out_tb.is_unorm_signed_int);
    store_tex_slot_cache(0u, 0u);
    return;
  }

  DecodedTextureInfo info{};
  if (!DescribeGuestTextureCachedLocked(state, fetch, &info)) {
    out_tb.sampler_key = DecodeSamplerKey(fetch[0], fetch[3], 0u, false);
    RecordCaptureTexFailure("describe", tex_addr, fetch);
    return;
  }
  out_tb.dims[0] = info.width;
  out_tb.dims[1] = info.height;
  out_tb.dims[2] = info.depth_or_layers;
  ResolveGuestTextureSwizzleAndSigns(guest_swizzle, guest_sign_mode, info.format_swizzle,
                                     info.decoded_signed_mask, info.decoded_signed_mask == 0u,
                                     out_tb.swizzle, out_tb.sign_mode,
                                     out_tb.is_unorm_signed_int);

  const uint32_t base_flush = ReadTexBaseFlush(state, base, tex_addr, guest_slot, "3d");
  const bool dirty =
      state.dirty_tex_addrs.contains(tex_addr) || (base_flush != kTexBaseFlushCleanValue);
  uint32_t effective_mip_count = info.mip_count;
  uint32_t effective_mip_phys_base = info.mip_phys_base;
  auto tex_it = state.uploaded_tex_keys.find(info.key);
  const bool already_uploaded = (tex_it != state.uploaded_tex_keys.end());
  if ((dirty || !already_uploaded) && !phys_span.empty()) {
    if (dirty && already_uploaded) {
      state.telemetry.dirty_tex_count += 1u;
    }
    if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver(); drv != nullptr) {
      if (info.phys_size_bytes > 0u) {
        drv->WatchPhysicalRange(info.phys_base, info.phys_size_bytes, /*allow_soft_watch=*/false);
      }
      if (info.mip_phys_base != 0u && info.mip_phys_size_bytes > 0u) {
        drv->WatchPhysicalRange(info.mip_phys_base, info.mip_phys_size_bytes,
                                /*allow_soft_watch=*/false);
      }
    }
    TextureUploadCmd upload{};
    if (DecodeGuestTextureTimedLocked(state, fetch,
                                      reinterpret_cast<const uint8_t*>(phys_span.data()),
                                      phys_span.size(), &upload, &info)) {
      const uint32_t tex_end = static_cast<uint32_t>(std::min<uint64_t>(
          static_cast<uint64_t>(info.phys_base) + static_cast<uint64_t>(info.phys_size_bytes),
          static_cast<uint64_t>(kPhysicalMemWindowBytes)));
      const uint32_t mip_end =
          (info.mip_phys_base != 0u && info.mip_phys_size_bytes > 0u)
              ? static_cast<uint32_t>(std::min<uint64_t>(
                    static_cast<uint64_t>(info.mip_phys_base) +
                        static_cast<uint64_t>(info.mip_phys_size_bytes),
                    static_cast<uint64_t>(kPhysicalMemWindowBytes)))
              : 0u;
      effective_mip_count = info.mip_count;
      effective_mip_phys_base = info.mip_phys_base;
      UpsertPendingUploadLocked(state, std::move(upload));
      auto [ins_it, inserted] = InsertOrAssignTexKeyLocked(
          state, info.key,
          CachedTexSpan{info.phys_base, info.phys_base, tex_end, info.mip_phys_base,
                        info.mip_phys_base, mip_end, info.mip_count, state.ref_epoch});
      (void)inserted;
      tex_it = ins_it;
      if (info.phys_base != 0u) {
        state.frame_referenced_tex_phys.insert(info.phys_base);
      }
      if (effective_mip_phys_base != 0u) {
        state.frame_referenced_tex_phys.insert(effective_mip_phys_base);
      }
    } else {
      RecordCaptureTexFailure("decode", tex_addr, fetch);
      tex_it = state.uploaded_tex_keys.find(info.key);
    }
    if (state.dirty_tex_addrs.erase(tex_addr) > 0u) {
      ++state.tex_binding_cache_gen;
    }
  } else if (already_uploaded) {
    effective_mip_count = tex_it->second.mip_count;
    effective_mip_phys_base = tex_it->second.mip_phys_base;
  }

  const bool allow_mips = (effective_mip_count > 1u);
  out_tb.sampler_key = DecodeSamplerKey(fetch[0], fetch[3], fetch[4], allow_mips);
  if (allow_mips) {
    const uint8_t max_valid_lod =
        static_cast<uint8_t>(std::min<uint32_t>(effective_mip_count - 1u, 15u));
    out_tb.sampler_key.max_lod = std::min(out_tb.sampler_key.max_lod, max_valid_lod);
    out_tb.sampler_key.min_lod = std::min(out_tb.sampler_key.min_lod, out_tb.sampler_key.max_lod);
  }

  out_tb.tex_key = info.key;
  if (info.key != 0u) {
    if (tex_it != state.uploaded_tex_keys.end()) {
      if (tex_it->second.last_ref_epoch != state.ref_epoch) {
        tex_it->second.last_ref_epoch = state.ref_epoch;
        if (info.phys_base != 0u) {
          state.frame_referenced_tex_phys.insert(info.phys_base);
        }
        if (effective_mip_phys_base != 0u) {
          state.frame_referenced_tex_phys.insert(effective_mip_phys_base);
        }
      }
      if (!state.dirty_tex_addrs.contains(tex_addr)) {
        store_tex_slot_cache(info.phys_base, effective_mip_phys_base);
      }
    } else {
      if (info.phys_base != 0u) {
        state.frame_referenced_tex_phys.insert(info.phys_base);
      }
      if (effective_mip_phys_base != 0u) {
        state.frame_referenced_tex_phys.insert(effective_mip_phys_base);
      }
    }
  }
}

bool PopulateDraw3DStateLocked(CaptureState& state,
                               uint8_t* base,
                               uint32_t dev,
                               uint8_t override_stream0_stride_dwords,
                               std::span<const std::byte> phys_span,
                               Draw3DCmd& draw,
                               bool& out_has_decl,
                               bool drain_watches = true) {
  if (drain_watches) {
    DrainPhysicalWriteWatchesLocked(state);
  }
  out_has_decl = false;

  const uint8_t* dev_ptr = rex::memory::GuestPtr(base, dev);
  const uint32_t vs_handle = LoadBeU32(dev_ptr + kDevActiveVertexShaderOffset);
  if (vs_handle == 0u) {
    return false;
  }
  const ShaderUsageSummary* vs_summary = nullptr;
  if (vs_handle == state.last_vs_handle && state.last_vs_summary != nullptr) {
    vs_summary = state.last_vs_summary;
  } else {
    vs_summary = EnsureShaderRegisteredLocked(state, base, vs_handle, XenosShaderStage::kVertex);
    if (vs_summary == nullptr) {
      return false;
    }
    state.last_vs_handle = vs_handle;
    state.last_vs_summary = vs_summary;
  }

  const uint32_t ps_handle = LoadBeU32(dev_ptr + kDevPixelShaderOffset);
  const ShaderUsageSummary* ps_summary = nullptr;
  if (ps_handle != 0u) {
    if (ps_handle == state.last_ps_handle && state.last_ps_summary != nullptr) {
      ps_summary = state.last_ps_summary;
    } else {
      ps_summary = EnsureShaderRegisteredLocked(state, base, ps_handle, XenosShaderStage::kPixel);
      if (ps_summary == nullptr) {
        return false;
      }
      state.last_ps_handle = ps_handle;
      state.last_ps_summary = ps_summary;
      // EnsureShaderRegisteredLocked clears cached pointers on new insert; refresh vs_summary too.
      if (state.last_vs_summary == nullptr) {
        if (auto it = state.registered_shaders.find(vs_handle);
            it != state.registered_shaders.end()) {
          vs_summary = &it->second;
          state.last_vs_handle = vs_handle;
          state.last_vs_summary = vs_summary;
        }
      }
    }
    draw.has_param_gen = (ps_summary->sq_program_cntl & (1u << 18u)) != 0u;
    draw.param_gen_pos = static_cast<uint8_t>((ps_summary->sq_context_misc >> 8u) & 0xFFu);
  } else {
    draw.has_param_gen = false;
    draw.param_gen_pos = 0u;
  }

  draw.vs_handle = vs_handle;
  draw.ps_handle = ps_handle;
  draw.topology = NativePrimTopology::kTriangleList;
  draw.index_count = 0u;
  draw.vertex_count = 0u;
  draw.is_indexed = false;
  draw.ib_cache_key = 0u;
  draw.inline_vb_offset = 0u;
  draw.inline_vb_size = 0u;
  draw.inline_ib_first = 0u;
  draw.inline_ib_count = 0u;

  uint8_t stream_strides[16]{};
  std::memcpy(stream_strides, dev_ptr + kDevStreamStridesOffset, 16u);
  if (override_stream0_stride_dwords != 0u) {
    stream_strides[0] = override_stream0_stride_dwords;
  }

  const uint32_t decl_va = LoadBeU32(dev_ptr + kDevVertexDeclOffset);
  if (decl_va != 0u) {
    const uint8_t* decl_ptr = rex::memory::GuestPtr(base, decl_va);
    const uint32_t elem_count =
        std::min<uint32_t>(LoadBeU32(decl_ptr + kDeclElemCountOffset), 32u);
    const uint8_t* elems_ptr = decl_ptr + kDeclElementsOffset;
    const size_t raw_bytes = static_cast<size_t>(elem_count) * kDeclElementStrideBytes;
    uint32_t decl_slot_h = (decl_va * 0x9E3779B1u) ^ (elem_count * 0x85EBCA77u);
    for (uint32_t w = 0u; w < 4u; ++w) {
      uint32_t sw = 0u;
      std::memcpy(&sw, stream_strides + w * 4u, sizeof(sw));
      decl_slot_h ^= sw * (0xC2B2AE3Du + w * 0x27D4EB2Fu);
    }
    decl_slot_h ^= decl_slot_h >> 16u;
    VertexDeclCacheEntry& dentry =
        state.vertex_decl_cache[decl_slot_h & (kVertexDeclCacheSize - 1u)];
    if (dentry.valid && dentry.decl_va == decl_va && dentry.elem_count == elem_count &&
        std::memcmp(dentry.stream_strides, stream_strides, 16u) == 0 &&
        (raw_bytes == 0u || std::memcmp(dentry.raw_elems, elems_ptr, raw_bytes) == 0)) {
      draw.decl.element_count = elem_count;
      std::memcpy(draw.decl.stream_strides_dwords, stream_strides, 16u);
      if (elem_count > 0u) {
        std::memcpy(draw.decl.elements, dentry.decl.elements,
                    static_cast<size_t>(elem_count) * sizeof(GuestVertexElement));
      }
      draw.decl_hash = dentry.decl_hash;
      out_has_decl = (elem_count > 0u);
    } else {
      draw.decl.element_count = elem_count;
      std::memcpy(draw.decl.stream_strides_dwords, stream_strides, 16u);
      for (uint32_t i = 0u; i < elem_count; ++i) {
        const uint8_t* e_ptr = elems_ptr + i * kDeclElementStrideBytes;
        GuestVertexElement& e = draw.decl.elements[i];
        e.stream = LoadBeU16(e_ptr + 0u);
        e.offset = LoadBeU16(e_ptr + 2u);
        e.type = LoadBeU32(e_ptr + 4u);
        e.method = e_ptr[8];
        e.usage = e_ptr[9];
        e.usage_index = e_ptr[10];
      }
      draw.decl_hash = draw.decl.ComputeHash();
      out_has_decl = (elem_count > 0u);

      dentry.valid = true;
      dentry.decl_va = decl_va;
      dentry.elem_count = elem_count;
      std::memcpy(dentry.stream_strides, stream_strides, 16u);
      if (raw_bytes > 0u) {
        std::memcpy(dentry.raw_elems, elems_ptr, raw_bytes);
      }
      dentry.decl.element_count = elem_count;
      std::memcpy(dentry.decl.stream_strides_dwords, stream_strides, 16u);
      if (elem_count > 0u) {
        std::memcpy(dentry.decl.elements, draw.decl.elements,
                    static_cast<size_t>(elem_count) * sizeof(GuestVertexElement));
      }
      dentry.decl_hash = draw.decl_hash;
    }
  } else {
    draw.decl.element_count = 0u;
    draw.decl_hash = 0u;
  }

  const uint32_t blend_flags = LoadBeU32(dev_ptr + kDevBlendAndPresentFlagsOffset);
  const uint32_t rb_blend0 = LoadBeU32(dev_ptr + kDevRbBlendControl0Offset);
  const uint32_t rb_cmask = LoadBeU32(dev_ptr + kDevRbColorMaskOffset);
  if (state.last_blend_valid && blend_flags == state.last_blend_flags &&
      rb_blend0 == state.last_rb_blend0 && rb_cmask == state.last_rb_cmask) {
    draw.blend_key = state.last_blend_key;
  } else {
    draw.blend_key = DecodeBlendState(blend_flags, rb_blend0, rb_cmask);
    state.last_blend_valid = true;
    state.last_blend_flags = blend_flags;
    state.last_rb_blend0 = rb_blend0;
    state.last_rb_cmask = rb_cmask;
    state.last_blend_key = draw.blend_key;
  }
  for (uint32_t i = 0u; i < 4u; ++i) {
    draw.blend_factor[i] = LoadBeF32(dev_ptr + kDevRbBlendRedOffset + i * 4u);
  }

  const uint32_t rb_colorctrl = LoadBeU32(dev_ptr + kDevRbColorControlOffset);
  const float alpha_ref = LoadBeF32(dev_ptr + kDevRbAlphaRefOffset);
  const uint32_t rb_color_info = LoadBeU32(dev_ptr + kDevRbColorInfoOffset);
  const uint32_t exp_bias_raw = (rb_color_info >> 20u) & 0x3Fu;
  const int32_t exp_bias = static_cast<int32_t>(exp_bias_raw << 26u) >> 26;
  const float exp_bias_scale = (exp_bias == 0) ? 1.0f : std::ldexp(1.0f, exp_bias);
  draw.alpha_test[0] = (rb_colorctrl & 8u) != 0u ? 1.0f : 0.0f;
  draw.alpha_test[1] = static_cast<float>(rb_colorctrl & 7u);
  draw.alpha_test[2] = alpha_ref;
  draw.alpha_test[3] = exp_bias_scale;

  const bool has_depth = (LoadBeU32(dev_ptr + kDevDepthStencilOffset) != 0u);
  const uint32_t rb_depthctrl = LoadBeU32(dev_ptr + kDevRbDepthControlOffset);
  const uint32_t rb_stencil_ref_mask = LoadBeU32(dev_ptr + kDevRbStencilRefMaskOffset);
  const uint32_t rb_stencil_ref_mask_bf = LoadBeU32(dev_ptr + kDevRbStencilRefMaskBfOffset);
  if (state.last_ds_valid && has_depth == state.last_ds_has_depth &&
      rb_depthctrl == state.last_rb_depthctrl &&
      rb_stencil_ref_mask == state.last_rb_stencil_ref_mask &&
      rb_stencil_ref_mask_bf == state.last_rb_stencil_ref_mask_bf) {
    draw.ds_key = state.last_ds_key;
  } else {
    draw.ds_key = DecodeDepthStencilState(rb_depthctrl, rb_stencil_ref_mask, rb_stencil_ref_mask_bf,
                                          has_depth);
    state.last_ds_valid = true;
    state.last_ds_has_depth = has_depth;
    state.last_rb_depthctrl = rb_depthctrl;
    state.last_rb_stencil_ref_mask = rb_stencil_ref_mask;
    state.last_rb_stencil_ref_mask_bf = rb_stencil_ref_mask_bf;
    state.last_ds_key = draw.ds_key;
  }
  draw.stencil_ref = draw.ds_key.stencil_ref;

  const uint32_t pa_su_sc_mode_cntl = LoadBeU32(dev_ptr + kDevPaSuScModeCntlOffset);
  const uint32_t front_scale_raw = LoadBeU32(dev_ptr + kDevPaSuPolyOffsetFrontScaleOffset);
  const uint32_t front_offset_raw = LoadBeU32(dev_ptr + kDevPaSuPolyOffsetFrontOffsetOffset);
  const uint32_t back_scale_raw = LoadBeU32(dev_ptr + kDevPaSuPolyOffsetBackScaleOffset);
  const uint32_t back_offset_raw = LoadBeU32(dev_ptr + kDevPaSuPolyOffsetBackOffsetOffset);
  const uint32_t pa_cl_clip_cntl = LoadBeU32(dev_ptr + kDevPaClClipCntlOffset);
  if (state.last_raster_valid && pa_su_sc_mode_cntl == state.last_pa_su_sc_mode_cntl &&
      pa_cl_clip_cntl == state.last_pa_cl_clip_cntl &&
      front_scale_raw == state.last_poly_front_scale_raw &&
      front_offset_raw == state.last_poly_front_offset_raw &&
      back_scale_raw == state.last_poly_back_scale_raw &&
      back_offset_raw == state.last_poly_back_offset_raw) {
    draw.raster_key = state.last_raster_key;
  } else {
    draw.raster_key = DecodeRasterizerState(
        pa_su_sc_mode_cntl, std::bit_cast<float>(front_scale_raw),
        std::bit_cast<float>(front_offset_raw),
        (pa_cl_clip_cntl & kPaClClipCntlClipDisableBit) != 0u,
        std::bit_cast<float>(back_scale_raw), std::bit_cast<float>(back_offset_raw));
    state.last_raster_valid = true;
    state.last_pa_su_sc_mode_cntl = pa_su_sc_mode_cntl;
    state.last_pa_cl_clip_cntl = pa_cl_clip_cntl;
    state.last_poly_front_scale_raw = front_scale_raw;
    state.last_poly_front_offset_raw = front_offset_raw;
    state.last_poly_back_scale_raw = back_scale_raw;
    state.last_poly_back_offset_raw = back_offset_raw;
    state.last_raster_key = draw.raster_key;
  }

  const uint8_t* vp_ptr = dev_ptr + kDevViewportOffset;
  draw.viewport[0] = static_cast<float>(LoadBeU32(vp_ptr + 0u));
  draw.viewport[1] = static_cast<float>(LoadBeU32(vp_ptr + 4u));
  draw.viewport[2] = static_cast<float>(LoadBeU32(vp_ptr + 8u));
  draw.viewport[3] = static_cast<float>(LoadBeU32(vp_ptr + 12u));
  draw.viewport[4] = LoadBeF32(vp_ptr + 16u);
  draw.viewport[5] = LoadBeF32(vp_ptr + 20u);

  draw.scissor_enabled = LoadBeU32(dev_ptr + kDevScissorTestEnableOffset) != 0u;
  const uint8_t* scissor_ptr = dev_ptr + kDevScissorRectOffset;
  for (uint32_t i = 0u; i < 4u; ++i) {
    draw.scissor[i] = LoadBeI32(scissor_ptr + i * 4u);
  }

  const bool has_color = (LoadBeU32(dev_ptr + kDevRenderTargetsOffset) != 0u) && state.has_color_rt;
  draw.guest_rt_w = has_color ? state.current_rt_w : state.current_ds_w;
  draw.guest_rt_h = has_color ? state.current_rt_h : state.current_ds_h;

  draw.vte_cntl = LoadBeU32(dev_ptr + kDevPaClVteCntlOffset);
  draw.pix_center = LoadBeU32(dev_ptr + kDevPaSuVtxCntlOffset);
  draw.indx_offset = LoadBeI32(dev_ptr + kDevVgtIndxOffset);

  // Snapshot VS/PS float constants directly into compacted shader layout when sparse compaction
  // is active (matching Tier2ShaderEntry::const_ranges_hash 1:1 for zero-copy backend push),
  // deduplicating unchanged consecutive draws before single-pass SIMD BE->LE snapshot.
  auto snapshot_consts = [&](const uint8_t* src_ptr, const ShaderUsageSummary& summary,
                             uint32_t* last_raw, uint32_t& last_offset, uint32_t& last_floats,
                             uint64_t& last_layout_hash, uint32_t& out_offset, uint32_t& out_count,
                             uint64_t& out_layout_hash) {
    const size_t pool_size = state.current_d3d.const_pool.size();
    if (summary.const_compacted && summary.const_ranges_hash != 0u) {
      const uint32_t packed_vec4s =
          std::clamp<uint32_t>(summary.packed_vec4_count, 16u, kShaderConstRegCount);
      const uint32_t float_count = packed_vec4s * 4u;
      const std::span<const XenosConstSlotRange> ranges(summary.const_ranges);
      const bool can_reuse =
          (last_layout_hash == summary.const_ranges_hash && last_floats == float_count &&
           static_cast<size_t>(last_offset) + static_cast<size_t>(float_count) <= pool_size);
      if (can_reuse && CompactedBeFloatsMatchRaw(src_ptr, ranges, last_raw, float_count)) {
        out_offset = last_offset;
        out_count = float_count;
        out_layout_hash = summary.const_ranges_hash;
        return;
      }
      out_offset = static_cast<uint32_t>(pool_size);
      out_count = float_count;
      out_layout_hash = summary.const_ranges_hash;
      state.current_d3d.const_pool.resize(pool_size + float_count);
      CopyCompactedBeFloatsToLeAndSaveRaw(
          src_ptr, ranges, last_raw, state.current_d3d.const_pool.data() + out_offset, float_count);
      last_offset = out_offset;
      last_floats = float_count;
      last_layout_hash = summary.const_ranges_hash;
      return;
    }
    const uint32_t vec4s =
        std::clamp<uint32_t>(summary.const_vec4_count, 16u, kShaderConstRegCount);
    const uint32_t float_count = vec4s * 4u;
    const bool can_reuse =
        (last_layout_hash == 0u && last_floats >= float_count &&
         static_cast<size_t>(last_offset) + static_cast<size_t>(float_count) <= pool_size);
    if (can_reuse &&
        std::memcmp(src_ptr, last_raw, static_cast<size_t>(float_count) * sizeof(uint32_t)) == 0) {
      out_offset = last_offset;
      out_count = float_count;
      out_layout_hash = 0u;
      return;
    }
    out_offset = static_cast<uint32_t>(pool_size);
    out_count = float_count;
    out_layout_hash = 0u;
    state.current_d3d.const_pool.resize(pool_size + float_count);
    CopyBeFloatsToLeAndSaveRaw(src_ptr, last_raw, state.current_d3d.const_pool.data() + out_offset,
                               float_count);
    last_offset = out_offset;
    last_floats = float_count;
    last_layout_hash = 0u;
  };
  const uint8_t* vs_const_ptr = dev_ptr + kDevVsConstantsOffset;
  snapshot_consts(vs_const_ptr, *vs_summary, state.last_vs_const_raw, state.last_vs_const_offset,
                  state.last_vs_const_floats, state.last_vs_const_layout_hash, draw.vs_const_offset,
                  draw.vs_const_count, draw.vs_const_layout_hash);

  if (ps_handle != 0u && ps_summary != nullptr) {
    const uint8_t* ps_const_ptr = dev_ptr + kDevPsConstantsOffset;
    snapshot_consts(ps_const_ptr, *ps_summary, state.last_ps_const_raw, state.last_ps_const_offset,
                    state.last_ps_const_floats, state.last_ps_const_layout_hash,
                    draw.ps_const_offset, draw.ps_const_count, draw.ps_const_layout_hash);
  } else {
    draw.ps_const_offset = 0u;
    draw.ps_const_count = 0u;
    draw.ps_const_layout_hash = 0u;
  }

  if (vs_summary->uses_bools) {
    const uint8_t* vs_bool_ptr = dev_ptr + kDevVsBoolConstantsOffset;
    for (uint32_t i = 0u; i < 4u; ++i) {
      draw.vs_bools[i] = LoadBeU32(vs_bool_ptr + i * 4u);
    }
  } else {
    std::memset(draw.vs_bools, 0, sizeof(draw.vs_bools));
  }
  if (ps_summary != nullptr && ps_summary->uses_bools) {
    const uint8_t* ps_bool_ptr = dev_ptr + kDevPsBoolConstantsOffset;
    for (uint32_t i = 0u; i < 4u; ++i) {
      draw.ps_bools[i] = LoadBeU32(ps_bool_ptr + i * 4u);
    }
  } else {
    std::memset(draw.ps_bools, 0, sizeof(draw.ps_bools));
  }
  if (vs_summary->uses_loops) {
    const uint8_t* vs_int_ptr = dev_ptr + kDevVsIntConstantsOffset;
    for (uint32_t i = 0u; i < 16u; ++i) {
      draw.vs_ints[i] = LoadBeI32(vs_int_ptr + i * 4u);
    }
  } else {
    std::memset(draw.vs_ints, 0, sizeof(draw.vs_ints));
  }
  if (ps_summary != nullptr && ps_summary->uses_loops) {
    const uint8_t* ps_int_ptr = dev_ptr + kDevPsIntConstantsOffset;
    for (uint32_t i = 0u; i < 16u; ++i) {
      draw.ps_ints[i] = LoadBeI32(ps_int_ptr + i * 4u);
    }
  } else {
    std::memset(draw.ps_ints, 0, sizeof(draw.ps_ints));
  }

  // Bind PS textures (0..15) and VS textures (16..19). Clear alias/key sentinel fields on
  // inactive slots so PendingNativeFrameQueue::SummarizeFrame never sees stale bindings.
  if (ps_handle != 0u && ps_summary != nullptr) {
    const uint32_t ps_tex_mask = ps_summary->used_tex_mask & 0xFFFFu;
    for (uint32_t s = 0u; s < 16u; ++s) {
      if ((ps_tex_mask & (1u << s)) != 0u) {
        CaptureTexSlotLocked(state, base, dev_ptr, s, phys_span, draw.ps_textures[s], false);
      } else {
        draw.ps_textures[s].tex_key = 0u;
        draw.ps_textures[s].rt_alias = 0u;
        draw.ps_textures[s].is_depth_alias = false;
      }
    }
  } else {
    for (uint32_t s = 0u; s < 16u; ++s) {
      draw.ps_textures[s].tex_key = 0u;
      draw.ps_textures[s].rt_alias = 0u;
      draw.ps_textures[s].is_depth_alias = false;
    }
  }
  const uint32_t vs_tex_mask = (vs_summary->used_tex_mask >> 16u) & 0x0Fu;
  for (uint32_t s = 0u; s < 4u; ++s) {
    if ((vs_tex_mask & (1u << s)) != 0u) {
      CaptureTexSlotLocked(state, base, dev_ptr, 16u + s, phys_span, draw.vs_textures[s], false);
    } else {
      draw.vs_textures[s].tex_key = 0u;
      draw.vs_textures[s].rt_alias = 0u;
      draw.vs_textures[s].is_depth_alias = false;
    }
  }

  // Bind active vertexFetch[0..17] (vf78..vf95), prioritizing stream 0 (vf95) downward.
  uint32_t want_vf_mask = 0u;
  if (vs_summary->has_vfetch_patches && out_has_decl) {
    for (uint32_t e_idx = 0u; e_idx < draw.decl.element_count; ++e_idx) {
      const uint32_t stream = draw.decl.elements[e_idx].stream;
      if (stream < 16u) {
        const uint32_t vf_slot = 95u - stream;
        if (vf_slot >= kVertexFetchSlotBase &&
            vf_slot < kVertexFetchSlotBase + kVertexFetchSlotCount) {
          want_vf_mask |= (1u << (vf_slot - kVertexFetchSlotBase));
        }
      }
    }
    want_vf_mask |= (1u << (95u - kVertexFetchSlotBase));
    want_vf_mask |= vs_summary->used_vf_mask;
  } else if (vs_summary->used_vf_mask != 0u) {
    want_vf_mask = vs_summary->used_vf_mask;
  } else {
    want_vf_mask = (1u << kVertexFetchSlotCount) - 1u;
  }

  uint32_t vf_out_idx = 0u;
  const uint8_t* phys_bytes = reinterpret_cast<const uint8_t*>(phys_span.data());
  for (int32_t i = static_cast<int32_t>(kVertexFetchSlotCount) - 1; i >= 0 && vf_out_idx < 8u;
       --i) {
    if (override_stream0_stride_dwords != 0u && i == 17) {
      continue;  // Stream 0 (vf95) is supplied from inline_vb_bytes on flush.
    }
    if ((want_vf_mask & (1u << static_cast<uint32_t>(i))) == 0u) {
      continue;
    }
    const uint8_t* vf_ptr =
        dev_ptr + kDevVertexFetchOffset + static_cast<uint32_t>(i) * kVertexFetchStrideBytes;
    const uint32_t dw0 = LoadBeU32(vf_ptr + 0u);
    const uint32_t dw1 = LoadBeU32(vf_ptr + 4u);
    const uint32_t vb_addr = dw0 & ~3u;
    const uint32_t byte_size = dw1 & 0x03FFFFFCu;
    const uint8_t endian = static_cast<uint8_t>(dw1 & 3u);
    if (vb_addr == 0u || byte_size == 0u) {
      continue;
    }
    const uint32_t phys = GuestVaToPhys(vb_addr);
    if (phys_bytes == nullptr || phys >= phys_span.size() ||
        byte_size > phys_span.size() - phys) {
      continue;
    }

    // Direct-mapped fast hit cache for static non-streaming VBs (invalidated via buf_cache_gen on
    // any erase, streaming promotion/demotion, or active_vb_version mutation).
    const uint32_t vb_cache_idx =
        ((phys >> 4u) ^ (byte_size * 0x9E3779B1u) ^ static_cast<uint32_t>(endian)) &
        (kBufHitCacheSize - 1u);
    VbHitCacheEntry& vb_ce = state.vb_hit_cache[vb_cache_idx];
    if (vb_ce.cache_gen == state.buf_cache_gen && vb_ce.phys == phys &&
        vb_ce.byte_size == byte_size && vb_ce.endian == endian) {
      if (vb_ce.last_ref_epoch != state.ref_epoch) {
        vb_ce.last_ref_epoch = state.ref_epoch;
        if (auto vb_it = state.uploaded_vb_keys.find(vb_ce.vb_key);
            vb_it != state.uploaded_vb_keys.end()) {
          vb_it->second.last_ref_epoch = state.ref_epoch;
        }
        if (phys != 0u) {
          state.frame_referenced_vb_phys.insert(phys);
        }
      }
      Draw3DVfSlot& slot = draw.vf_slots[vf_out_idx++];
      slot.vf_index = static_cast<uint8_t>(kVertexFetchSlotBase + static_cast<uint32_t>(i));
      slot.vb_cache_key = vb_ce.vb_key;
      slot.phys_addr = phys;
      slot.byte_size = byte_size;
      slot.endian = endian;
      slot.inline_offset = 0u;
      continue;
    }

    bool used_streaming = false;
    bool streaming_cap_fallback = false;
    if (byte_size <= kMaxStreamingVbBytes && !state.streaming_vb_phys.empty()) {
      if (auto sit = state.streaming_vb_phys.find(phys); sit != state.streaming_vb_phys.end()) {
        StreamingVbEntry& sentry = sit->second;
        sentry.last_used_frame = state.frame_counter;
        if ((state.frame_counter & 15u) == 0u && sentry.last_hash_frame != state.frame_counter) {
          const uint64_t content_hash = HashBufferBytes64(phys_bytes + phys, byte_size);
          if (sentry.last_hash_frame != std::numeric_limits<uint64_t>::max() &&
              sentry.last_byte_size == byte_size && sentry.last_content_hash == content_hash) {
            if (sentry.unchanged_frames < std::numeric_limits<uint16_t>::max()) {
              ++sentry.unchanged_frames;
            }
          } else {
            sentry.unchanged_frames = 0u;
          }
          sentry.last_content_hash = content_hash;
          sentry.last_byte_size = byte_size;
          sentry.last_hash_frame = state.frame_counter;
        }
        auto& inline_vb = state.current_d3d.inline_vb_bytes;
        const StreamingSliceKey skey{phys, byte_size};
        uint32_t inline_off = 0u;
        bool reused = false;
        if (auto prev_it = state.frame_streaming_vb_slices.find(skey);
            prev_it != state.frame_streaming_vb_slices.end()) {
          const size_t prev_off = prev_it->second;
          if (prev_off <= inline_vb.size() && byte_size <= inline_vb.size() - prev_off &&
              std::memcmp(inline_vb.data() + prev_off, phys_bytes + phys, byte_size) == 0) {
            inline_off = prev_it->second;
            reused = true;
          } else {
            // Mutated within the same frame: keep marked active so demotion never triggers.
            sentry.unchanged_frames = 0u;
            state.telemetry.stream_vb_midframe_mutations += 1u;
            if (byte_size > state.telemetry.max_stream_vb_midframe_mut_bytes) {
              state.telemetry.max_stream_vb_midframe_mut_bytes = byte_size;
            }
          }
        }
        if (reused) {
          used_streaming = true;
        } else {
          const size_t aligned_off = (inline_vb.size() + 3u) & ~size_t(3u);
          if (aligned_off <= kMaxInlineVbFrameBytes &&
              byte_size <= kMaxInlineVbFrameBytes - aligned_off &&
              aligned_off <= std::numeric_limits<uint32_t>::max() &&
              byte_size <= std::numeric_limits<uint32_t>::max() - aligned_off) {
            inline_vb.resize(aligned_off, 0u);
            inline_off = static_cast<uint32_t>(inline_vb.size());
            inline_vb.insert(inline_vb.end(), phys_bytes + phys, phys_bytes + phys + byte_size);
            state.frame_streaming_vb_slices[skey] = inline_off;
            used_streaming = true;
          } else {
            streaming_cap_fallback = true;
          }
        }
        if (used_streaming) {
          state.telemetry.stream_vb_hits += 1u;
          Draw3DVfSlot& slot = draw.vf_slots[vf_out_idx++];
          slot.vf_index = static_cast<uint8_t>(kVertexFetchSlotBase + static_cast<uint32_t>(i));
          slot.vb_cache_key = 0u;
          slot.phys_addr = phys;
          slot.byte_size = byte_size;
          slot.endian = endian;
          slot.inline_offset = inline_off;
        }
      }
    }
    if (used_streaming) {
      continue;
    }

    const uint64_t vb_base_key = ComputeVbKey(phys, byte_size, endian);
    uint64_t vb_key = 0u;
    if (streaming_cap_fallback) {
      // Unique per-draw fallback key: bypass uploaded_vb_keys lookup/insert so mid-frame
      // mutations under inline-cap overflow never collide or silently reuse stale data.
      vb_key = ApplyBufVersion(vb_base_key, state.next_buf_version++);
      BufferUploadCmd up{};
      up.key = vb_key;
      up.phys_addr = phys;
      up.is_index = false;
      up.data.resize(byte_size);
      std::memcpy(up.data.data(), phys_bytes + phys, byte_size);
      UpsertPendingBufUploadLocked(state, std::move(up));
      if (phys != 0u) {
        state.frame_referenced_vb_phys.insert(phys);
        state.pending_post_evict_vb_phys.insert(phys);
      }
    } else {
      uint64_t vb_version = 0u;
      if (!state.active_vb_version.empty()) {
        if (auto vit = state.active_vb_version.find(vb_base_key);
            vit != state.active_vb_version.end()) {
          vb_version = vit->second.version;
        }
      }
      vb_key = ApplyBufVersion(vb_base_key, vb_version);
      auto vb_it = state.uploaded_vb_keys.find(vb_key);
      if (vb_it == state.uploaded_vb_keys.end()) {
        if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver()) {
          drv->WatchPhysicalRange(phys, byte_size, ShouldAllowSoftWatchForBuffer(byte_size));
        }
        BufferUploadCmd up{};
        up.key = vb_key;
        up.phys_addr = phys;
        up.is_index = false;
        up.data.resize(byte_size);
        std::memcpy(up.data.data(), phys_bytes + phys, byte_size);
        UpsertPendingBufUploadLocked(state, std::move(up));
        EmplaceOrAssignVbKeyLocked(
            state, vb_key,
            CachedVbSpan{phys, phys, phys + byte_size, vb_base_key, state.ref_epoch});
        if (phys != 0u) {
          state.recent_soft_evicted_vbs.erase(phys);
          state.frame_referenced_vb_phys.insert(phys);
        }
      } else if (vb_it->second.last_ref_epoch != state.ref_epoch) {
        vb_it->second.last_ref_epoch = state.ref_epoch;
        if (phys != 0u) {
          state.frame_referenced_vb_phys.insert(phys);
        }
      }
      vb_ce.cache_gen = state.buf_cache_gen;
      vb_ce.last_ref_epoch = state.ref_epoch;
      vb_ce.phys = phys;
      vb_ce.byte_size = byte_size;
      vb_ce.endian = endian;
      vb_ce.vb_key = vb_key;
    }
    Draw3DVfSlot& slot = draw.vf_slots[vf_out_idx++];
    slot.vf_index = static_cast<uint8_t>(kVertexFetchSlotBase + static_cast<uint32_t>(i));
    slot.vb_cache_key = vb_key;
    slot.phys_addr = phys;
    slot.byte_size = byte_size;
    slot.endian = endian;
    slot.inline_offset = 0u;
  }
  for (uint32_t s = vf_out_idx; s < 8u; ++s) {
    draw.vf_slots[s].vf_index = 0u;
  }

  return true;
}

uint32_t SamplerCountForShader(NativeShaderKind kind) noexcept {
  switch (kind) {
    case NativeShaderKind::kBlitUntextured:
      return 0u;
    case NativeShaderKind::kBlitTextured:
    case NativeShaderKind::kBlit8Bit:
      return 1u;
    case NativeShaderKind::kBlit8BitScreen:
    case NativeShaderKind::kBlitPaletted:
      return 2u;
    case NativeShaderKind::kYuvVideo:
      return 3u;
    case NativeShaderKind::kUnknown:
    default:
      return 0u;
  }
}

void FlushPendingImmediateDrawLocked(CaptureState& state, uint8_t* base) {
  if (!state.pending_draw.active) {
    return;
  }
  state.pending_draw.active = false;
  g_pending_immediate_draw_active.store(false, std::memory_order_release);
  if (base == nullptr || rex::savestate::IsGpuDiscardActive() ||
      state.pending_draw.vertex_ptr == 0u || state.pending_draw.vertex_count == 0u ||
      state.pending_draw.stride == 0u) {
    return;
  }
  const uint32_t remaining_u32 = std::numeric_limits<uint32_t>::max() - state.pending_draw.vertex_ptr;
  if (state.pending_draw.vertex_count > remaining_u32 / state.pending_draw.stride) {
    return;
  }
  const size_t byte_len =
      static_cast<size_t>(state.pending_draw.vertex_count) * static_cast<size_t>(state.pending_draw.stride);
  const uint8_t* vtx_src = GuestConstPtr(base, state.pending_draw.vertex_ptr);
  if (vtx_src == nullptr) {
    return;
  }

  if (state.pending_draw.is_3d) {
    Draw3DCmd draw = state.pending_draw.draw3d;
    auto& inline_vb = state.current_d3d.inline_vb_bytes;
    auto& inline_ib = state.current_d3d.inline_indices;

    // Align inline VB offset to 4 bytes for HLSL ByteAddressBuffer reads.
    const size_t aligned_off = (inline_vb.size() + 3u) & ~size_t(3u);
    if (aligned_off > std::numeric_limits<uint32_t>::max()) {
      return;
    }

    if (state.pending_draw.prim_type == kPrimRectList) {
      std::vector<uint8_t> expanded_verts;
      std::vector<uint32_t> expanded_indices;
      const GuestVertexDeclKey* decl_arg = state.pending_draw.has_decl ? &draw.decl : nullptr;
      if (!ExpandRectListRawVertices(state.pending_draw.vertex_count, state.pending_draw.stride,
                                     decl_arg, vtx_src, byte_len, expanded_verts,
                                     expanded_indices) ||
          expanded_verts.empty() || expanded_indices.empty()) {
        return;
      }
      if (expanded_verts.size() > std::numeric_limits<uint32_t>::max() - aligned_off) {
        return;
      }
      inline_vb.resize(aligned_off, 0u);
      draw.inline_vb_offset = static_cast<uint32_t>(inline_vb.size());
      draw.inline_vb_size = static_cast<uint32_t>(expanded_verts.size());
      inline_vb.insert(inline_vb.end(), expanded_verts.begin(), expanded_verts.end());

      draw.is_indexed = true;
      draw.topology = NativePrimTopology::kTriangleList;
      draw.inline_ib_first = static_cast<uint32_t>(inline_ib.size());
      draw.inline_ib_count = static_cast<uint32_t>(expanded_indices.size());
      draw.index_count = draw.inline_ib_count;
      inline_ib.insert(inline_ib.end(), expanded_indices.begin(), expanded_indices.end());
    } else {
      if (byte_len > std::numeric_limits<uint32_t>::max() - aligned_off) {
        return;
      }
      inline_vb.resize(aligned_off, 0u);
      draw.inline_vb_offset = static_cast<uint32_t>(inline_vb.size());
      draw.inline_vb_size = static_cast<uint32_t>(byte_len);
      inline_vb.insert(inline_vb.end(), vtx_src, vtx_src + byte_len);

      if (state.pending_draw.prim_type == kPrimTriangleList) {
        draw.is_indexed = false;
        draw.topology = NativePrimTopology::kTriangleList;
        draw.vertex_count = state.pending_draw.vertex_count;
      } else if (state.pending_draw.prim_type == kPrimLineList) {
        draw.is_indexed = false;
        draw.topology = NativePrimTopology::kLineList;
        draw.vertex_count = state.pending_draw.vertex_count;
      } else if (state.pending_draw.prim_type == kPrimPointList) {
        draw.is_indexed = false;
        draw.topology = NativePrimTopology::kPointList;
        draw.vertex_count = state.pending_draw.vertex_count;
      } else {
        NativePrimTopology topo = NativePrimTopology::kTriangleList;
        std::vector<uint32_t> expanded_indices;
        if (!BuildAutoIndexList(state.pending_draw.prim_type, state.pending_draw.vertex_count,
                                &topo, expanded_indices) ||
            expanded_indices.empty()) {
          return;
        }
        draw.is_indexed = true;
        draw.topology = topo;
        draw.inline_ib_first = static_cast<uint32_t>(inline_ib.size());
        draw.inline_ib_count = static_cast<uint32_t>(expanded_indices.size());
        draw.index_count = draw.inline_ib_count;
        inline_ib.insert(inline_ib.end(), expanded_indices.begin(), expanded_indices.end());
      }
    }

    // Bind inline VB at stream 0 (vf95) with k8in32 (2u), shifting any secondary streams right.
    for (int32_t s = 7; s >= 1; --s) {
      draw.vf_slots[s] = draw.vf_slots[s - 1];
    }
    draw.vf_slots[0] = Draw3DVfSlot{95u, 0u, 0u, draw.inline_vb_size, kEndianMode8In32,
                                    draw.inline_vb_offset};

    const uint32_t draw_idx = static_cast<uint32_t>(state.current_d3d.draws_3d.size());
    state.current_d3d.draws_3d.push_back(draw);
    state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, draw_idx});
    return;
  }

  const uint32_t first_vtx = static_cast<uint32_t>(state.current_frame.vertices.size());
  const size_t emitted = UnpackImmediateVertices(
      state.pending_draw.prim_type, state.pending_draw.vertex_count, state.pending_draw.stride,
      vtx_src, byte_len, state.pending_draw.cmd.shader_kind == NativeShaderKind::kYuvVideo,
      state.current_frame.vertices);
  if (emitted == 0u) {
    return;
  }
  state.pending_draw.cmd.first_vertex = first_vtx;
  state.pending_draw.cmd.vertex_count = static_cast<uint32_t>(emitted);
  const uint32_t draw_idx = static_cast<uint32_t>(state.current_frame.draws.size());
  state.current_frame.draws.push_back(state.pending_draw.cmd);
  state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kDraw2D, draw_idx});
}

std::span<const std::byte> AcquirePhysMemSpan() {
  Doa4NativeGraphicsDriver* drv = ActiveNativeDriver();
  rex::IPhysicalMemory* phys = drv != nullptr ? drv->PhysicalMemory() : nullptr;
  if (phys == nullptr) {
    return {};
  }
  const auto span_res = phys->GetReadOnlyPhysicalSpan({0u, kPhysicalMemWindowBytes});
  if (!span_res) {
    return {};
  }
  return *span_res;
}

inline std::span<const std::byte> AcquirePhysMemSpanLocked(CaptureState& state) {
  if (!state.cached_phys_span.empty()) {
    return state.cached_phys_span;
  }
  state.cached_phys_span = AcquirePhysMemSpan();
  return state.cached_phys_span;
}

void MaybeFlushMidFrameChunk(uint8_t* base) {
  (void)base;
  Doa4NativeGraphicsDriver* drv = ActiveNativeDriver();
  if (drv == nullptr || !drv->CanStreamMidFrameChunk()) {
    return;
  }
  const bool effective_discard =
      rex::savestate::IsGpuDiscardActive() || drv->IsGpuDiscardActive();
  if (effective_discard) {
    return;
  }
  NativeFrameBundle chunk_bundle;
  std::vector<TextureUploadCmd> uploads;
  std::vector<BufferUploadCmd> buf_uploads;
  std::vector<EvictResourceCmd> pre_evictions;
  bool do_submit = false;
  {
    CaptureState& state = GetState();
    std::lock_guard<std::mutex> lock(state.mutex);
    if (ShouldFlushMidFrameChunk(drv->IsMidFrameChunkStreamingEnabled(), drv->HasSurface(),
                                 effective_discard, state.pending_draw.active,
                                 state.chunks_emitted_this_frame,
                                 static_cast<uint32_t>(state.current_d3d.draws_3d.size()))) {
      do_submit = true;
      state.chunks_emitted_this_frame += 1u;
      chunk_bundle.cmds = std::move(state.current_frame);
      chunk_bundle.d3d = std::move(state.current_d3d);
      NativeFrameBundle next_bundle = drv->AcquireRecycledBundle();
      state.current_frame = std::move(next_bundle.cmds);
      state.current_d3d = std::move(next_bundle.d3d);
      state.frame_streaming_vb_slices.clear();
      state.frame_streaming_ib_slices.clear();
      state.frame_streaming_ib_raw.clear();
      state.last_vs_const_floats = 0u;
      state.last_vs_const_offset = 0u;
      state.last_vs_const_layout_hash = 0u;
      state.last_ps_const_floats = 0u;
      state.last_ps_const_offset = 0u;
      state.last_ps_const_layout_hash = 0u;
      state.telemetry.const_pool_bytes_total +=
          static_cast<uint64_t>(chunk_bundle.d3d.const_pool.size()) * sizeof(float);
      state.telemetry.inline_vb_bytes_total +=
          static_cast<uint64_t>(chunk_bundle.d3d.inline_vb_bytes.size());
      uploads = std::move(state.pending_uploads);
      state.pending_uploads.clear();
      state.pending_upload_indices.clear();
      buf_uploads = std::move(state.pending_buf_uploads);
      state.pending_buf_uploads.clear();
      state.pending_buf_upload_indices.clear();
      pre_evictions = std::move(state.pending_evictions);
      state.pending_evictions.clear();
      // Seed Chunk 1 with the active RT and depth-stencil bindings so ExecuteRenderCommands
      // resumes on the exact targets Chunk 0 left bound.
      if (state.has_last_set_rt) {
        const uint32_t rt_idx = static_cast<uint32_t>(state.current_frame.set_rts.size());
        state.current_frame.set_rts.push_back(state.last_set_rt_cmd);
        state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kSetRt, rt_idx});
      }
      if (state.has_last_set_ds) {
        const uint32_t ds_idx = static_cast<uint32_t>(state.current_frame.set_ds.size());
        state.current_frame.set_ds.push_back(state.last_set_ds_cmd);
        state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kSetDs, ds_idx});
      }
    }
  }
  if (!do_submit) {
    return;
  }
  if (!drv->SubmitNativeChunk(std::move(chunk_bundle), std::move(uploads), std::move(buf_uploads),
                              std::move(pre_evictions))) {
    if (!uploads.empty() || !buf_uploads.empty() || !pre_evictions.empty()) {
      CaptureState& state = GetState();
      std::lock_guard<std::mutex> lock(state.mutex);
      if (!uploads.empty()) {
        CoalesceTextureUploads(uploads, std::move(state.pending_uploads));
        state.pending_uploads = std::move(uploads);
        RebuildPendingUploadIndicesLocked(state);
      }
      if (!buf_uploads.empty()) {
        CoalesceBufferUploads(buf_uploads, std::move(state.pending_buf_uploads));
        state.pending_buf_uploads = std::move(buf_uploads);
        RebuildPendingBufUploadIndicesLocked(state);
      }
      if (!pre_evictions.empty()) {
        AppendEvictions(pre_evictions, std::move(state.pending_evictions));
        state.pending_evictions = std::move(pre_evictions);
      }
    }
  }
}

}  // namespace

void CaptureBeginFrame(uint8_t* base) {
  (void)base;
  if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver(); drv != nullptr && !drv->HasSurface()) {
    return;
  }
  RefreshLowSpecOptionsSnapshot();
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  DrainBackendEvictionsLocked(state);
  (void)AcquirePhysMemSpanLocked(state);
  state.pending_draw.active = false;
  g_pending_immediate_draw_active.store(false, std::memory_order_release);
  state.current_frame.Clear();
  state.current_d3d.Clear();
  state.frame_streaming_vb_slices.clear();
  state.frame_streaming_ib_slices.clear();
  state.frame_streaming_ib_raw.clear();
  state.frame_referenced_tex_phys.clear();
  state.frame_referenced_vb_phys.clear();
  state.frame_referenced_ib_phys.clear();
  state.frame_referenced_rt_addrs.clear();
  state.last_vs_const_floats = 0u;
  state.last_vs_const_offset = 0u;
  state.last_vs_const_layout_hash = 0u;
  state.last_ps_const_floats = 0u;
  state.last_ps_const_offset = 0u;
  state.last_ps_const_layout_hash = 0u;
  state.chunks_emitted_this_frame = 0u;
  state.has_last_set_rt = false;
  state.has_last_set_ds = false;
  ++state.ref_epoch;
  state.current_rt_w = kDefaultRtWidth;
  state.current_rt_h = kDefaultRtHeight;
  state.current_ds_w = kDefaultRtWidth;
  state.current_ds_h = kDefaultRtHeight;
  state.has_color_rt = true;
  state.has_depth_rt = true;
  state.in_begin_frame_tiling = false;
  state.suppress_internal_clears = false;
  state.suppress_tiling_resolves = false;
  state.tiling_active = false;
  ResetSuppressionStateLocked(state);
}

void CaptureRegisterVertexShader(uint8_t* base, uint32_t blob_addr, uint32_t handle) {
  if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver(); drv != nullptr && !drv->HasSurface()) {
    return;
  }
  RegisterShaderBlob(base, blob_addr, handle, XenosShaderStage::kVertex);
}

void CaptureRegisterPixelShader(uint8_t* base, uint32_t blob_addr, uint32_t handle) {
  if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver(); drv != nullptr && !drv->HasSurface()) {
    return;
  }
  RegisterShaderBlob(base, blob_addr, handle, XenosShaderStage::kPixel);
}

void CaptureClearF(uint8_t* base,
                   uint32_t dev,
                   uint32_t flags,
                   uint32_t rect_addr,
                   uint32_t color_addr,
                   float clear_z,
                   uint32_t clear_stencil) {
  (void)dev;
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  if (base == nullptr || rex::savestate::IsGpuDiscardActive() || (flags & kClearAnyMask) == 0u) {
    return;
  }
  if (state.suppress_internal_clears || (state.in_begin_frame_tiling && state.tiling_active) ||
      state.suppress_resolve_count > 0u) {
    return;
  }
  EmitClearLocked(state, base, flags, rect_addr, color_addr, clear_z, clear_stencil);
}

void CaptureSetRenderTargetSlot(uint8_t* base, uint32_t dev, uint32_t slot, uint32_t target_addr) {
  (void)dev;
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  if (base == nullptr || rex::savestate::IsGpuDiscardActive() || slot != 0u) {
    return;
  }
  if (target_addr == 0u) {
    state.has_color_rt = false;
    const SetRenderTargetCmd cmd{0u, state.current_ds_w, state.current_ds_h, false,
                                 NativeTextureFormat::kR8G8B8A8Unorm, false};
    state.has_last_set_rt = true;
    state.last_set_rt_cmd = cmd;
    const uint32_t rt_idx = static_cast<uint32_t>(state.current_frame.set_rts.size());
    state.current_frame.set_rts.push_back(cmd);
    state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kSetRt, rt_idx});
    return;
  }
  const uint32_t default_targets =
      LoadBeU32(rex::memory::GuestPtr(base, kGlobalDefaultTargetsPtr));
  const uint32_t main_color_surf =
      default_targets != 0u
          ? LoadBeU32(rex::memory::GuestPtr(base, default_targets + kFrameTargetColorSurfaceOffset))
          : 0u;
  const bool is_main = (main_color_surf != 0u && target_addr == main_color_surf);
  uint32_t w = kDefaultRtWidth;
  uint32_t h = kDefaultRtHeight;
  NativeTextureFormat fmt = NativeTextureFormat::kR8G8B8A8Unorm;
  if (!is_main) {
    const uint32_t fb_w =
        (state.has_depth_rt && state.current_ds_w > 0u) ? state.current_ds_w : kDefaultRtWidth;
    const uint32_t fb_h =
        (state.has_depth_rt && state.current_ds_h > 0u) ? state.current_ds_h : kDefaultRtHeight;
    ReadGuestTexDims(base, target_addr, w, h, nullptr, fb_w, fb_h);
    const uint32_t fetch1 =
        LoadBeU32(rex::memory::GuestPtr(base, target_addr + kTexFetchBaseAddrOffset));
    const NativeTextureFormat decoded = DecodeXenosSurfaceFormat(fetch1 & 0x3Fu);
    if (decoded != NativeTextureFormat::kUnknown) {
      fmt = decoded;
    }
  }
  state.has_color_rt = true;
  state.current_rt_w = w;
  state.current_rt_h = h;
  state.known_rt_addrs.insert(target_addr);
  state.frame_referenced_rt_addrs.insert(target_addr);
  const uint16_t off_scale = is_main ? 100u : ActiveOffscreenScalePctLocked(state);
  const SetRenderTargetCmd cmd{target_addr, w, h, is_main, fmt, true, off_scale};
  state.has_last_set_rt = true;
  state.last_set_rt_cmd = cmd;
  const uint32_t rt_idx = static_cast<uint32_t>(state.current_frame.set_rts.size());
  state.current_frame.set_rts.push_back(cmd);
  state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kSetRt, rt_idx});
}

void CaptureSetDepthStencilTarget(uint8_t* base, uint32_t dev, uint32_t ds_addr) {
  (void)dev;
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  if (base == nullptr || rex::savestate::IsGpuDiscardActive()) {
    return;
  }
  if (ds_addr == 0u) {
    state.has_depth_rt = false;
    const SetDepthStencilCmd cmd{0u, 0u, 0u, false, false};
    state.has_last_set_ds = true;
    state.last_set_ds_cmd = cmd;
    const uint32_t ds_idx = static_cast<uint32_t>(state.current_frame.set_ds.size());
    state.current_frame.set_ds.push_back(cmd);
    state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kSetDs, ds_idx});
    return;
  }
  const uint32_t default_targets =
      LoadBeU32(rex::memory::GuestPtr(base, kGlobalDefaultTargetsPtr));
  const uint32_t main_ds_surf =
      default_targets != 0u
          ? LoadBeU32(rex::memory::GuestPtr(base, default_targets + kFrameTargetDepthSurfaceOffset))
          : 0u;
  const bool is_main = (main_ds_surf != 0u && ds_addr == main_ds_surf);
  uint32_t w = kDefaultRtWidth;
  uint32_t h = kDefaultRtHeight;
  if (!is_main) {
    const uint32_t fb_w =
        (state.has_color_rt && state.current_rt_w > 0u) ? state.current_rt_w : kDefaultRtWidth;
    const uint32_t fb_h =
        (state.has_color_rt && state.current_rt_h > 0u) ? state.current_rt_h : kDefaultRtHeight;
    ReadGuestTexDims(base, ds_addr, w, h, nullptr, fb_w, fb_h);
  }
  state.has_depth_rt = true;
  state.current_ds_w = w;
  state.current_ds_h = h;
  state.known_rt_addrs.insert(ds_addr);
  state.frame_referenced_rt_addrs.insert(ds_addr);
  const uint16_t off_scale = is_main ? 100u : ActiveOffscreenScalePctLocked(state);
  const SetDepthStencilCmd cmd{ds_addr, w, h, is_main, true, off_scale};
  state.has_last_set_ds = true;
  state.last_set_ds_cmd = cmd;
  const uint32_t ds_idx = static_cast<uint32_t>(state.current_frame.set_ds.size());
  state.current_frame.set_ds.push_back(cmd);
  state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kSetDs, ds_idx});
}

void CaptureBeginFrameTilingBefore(uint8_t* base, uint32_t frame_target_addr) {
  (void)frame_target_addr;
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  state.in_begin_frame_tiling = true;
}

void CaptureBeginFrameTilingAfter(uint8_t* base, uint32_t frame_target_addr) {
  (void)base;
  (void)frame_target_addr;
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  state.in_begin_frame_tiling = false;
}

void CaptureBeginTilingBefore(uint8_t* base,
                              uint32_t dev,
                              uint32_t clear_color_addr,
                              float clear_z,
                              uint32_t clear_stencil) {
  (void)dev;
  (void)clear_color_addr;
  (void)clear_z;
  (void)clear_stencil;
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  state.suppress_internal_clears = true;
}

void CaptureBeginTilingAfter(uint8_t* base,
                             uint32_t dev,
                             uint32_t clear_color_addr,
                             float clear_z,
                             uint32_t clear_stencil) {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  state.suppress_internal_clears = false;
  state.tiling_active = true;
  if (base == nullptr || rex::savestate::IsGpuDiscardActive() || dev == 0u) {
    return;
  }
  const uint32_t tiling_w = LoadBeU32(rex::memory::GuestPtr(base, dev + kDevTilingWidthOffset));
  const uint32_t tiling_h = LoadBeU32(rex::memory::GuestPtr(base, dev + kDevTilingHeightOffset));
  if (tiling_w > 0u && tiling_h > 0u) {
    state.current_rt_w = tiling_w;
    state.current_rt_h = tiling_h;
  }
  EmitClearLocked(state, base, kClearFullFlags, 0u, clear_color_addr, clear_z, clear_stencil);
}

void CaptureEndTilingBefore(uint8_t* base,
                            uint32_t dev,
                            uint32_t dest_tex_addr,
                            uint32_t clear_color_addr,
                            float clear_z,
                            uint32_t clear_stencil) {
  bool check_chunk_flush = false;
  {
    CaptureState& state = GetState();
    std::lock_guard<std::mutex> lock(state.mutex);
    FlushPendingImmediateDrawLocked(state, base);
    state.suppress_tiling_resolves = true;
    state.suppress_internal_clears = true;
    if (base == nullptr || rex::savestate::IsGpuDiscardActive() || dev == 0u ||
        dest_tex_addr == 0u) {
      return;
    }
    uint32_t tiling_w = LoadBeU32(rex::memory::GuestPtr(base, dev + kDevTilingWidthOffset));
    uint32_t tiling_h = LoadBeU32(rex::memory::GuestPtr(base, dev + kDevTilingHeightOffset));
    if (tiling_w == 0u || tiling_h == 0u) {
      tiling_w = state.current_rt_w;
      tiling_h = state.current_rt_h;
    }
    ResolveCmd res{};
    res.dest_tex_addr = dest_tex_addr;
    res.src_rt_w = state.current_rt_w;
    res.src_rt_h = state.current_rt_h;
    ReadGuestTexDims(base, dest_tex_addr, res.dest_w, res.dest_h);
    res.has_src_rect = true;
    res.src_rect[0] = 0;
    res.src_rect[1] = 0;
    res.src_rect[2] = static_cast<int32_t>(tiling_w);
    res.src_rect[3] = static_cast<int32_t>(tiling_h);
    res.has_dest_point = true;
    res.dest_point[0] = 0;
    res.dest_point[1] = 0;
    res.is_depth = false;
    res.offscreen_scale_pct = ActiveOffscreenScalePctLocked(state);

    const uint32_t dest_fetch3 =
        LoadBeU32(rex::memory::GuestPtr(base, dest_tex_addr + kTexFetch3Offset));
    const bool copy_dest_swap = (DecodeSwizzleChannel(dest_fetch3, 0u) != 0u);
    state.known_rt_addrs.insert(dest_tex_addr);
    state.frame_referenced_rt_addrs.insert(dest_tex_addr);
    state.rt_alias_addrs[dest_tex_addr] = copy_dest_swap;
    state.depth_alias_addrs.erase(dest_tex_addr);
    state.dirty_tex_addrs.erase(dest_tex_addr);
    ++state.tex_binding_cache_gen;
    const uint32_t res_idx = static_cast<uint32_t>(state.current_frame.resolves.size());
    state.current_frame.resolves.push_back(res);
    state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, res_idx});

    EmitClearLocked(state, base, kClearFullFlags, 0u, clear_color_addr, clear_z, clear_stencil);
    check_chunk_flush = (state.chunks_emitted_this_frame < kMaxMidFrameChunksPerFrame &&
                         state.current_d3d.draws_3d.size() >= kMidFrameChunkMinDraws);
  }
  if (check_chunk_flush) {
    MaybeFlushMidFrameChunk(base);
  }
}

void CaptureEndTilingAfter(uint8_t* base, uint32_t dev) {
  (void)base;
  (void)dev;
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  state.suppress_tiling_resolves = false;
  state.suppress_internal_clears = false;
  state.tiling_active = false;
}

void CaptureBeginVerticesBefore(uint8_t* base, uint32_t dev) {
  (void)dev;
  if (!g_pending_immediate_draw_active.load(std::memory_order_acquire)) {
    return;
  }
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
}

void CaptureBeginVerticesAfter(uint8_t* base,
                               uint32_t dev,
                               uint32_t prim_type,
                               uint32_t vertex_count,
                               uint32_t stride,
                               uint32_t vertex_ptr) {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  if (IsSuppressingDrawsLocked(state) || base == nullptr || rex::savestate::IsGpuDiscardActive() ||
      dev == 0u || vertex_ptr == 0u || vertex_count == 0u || stride == 0u) {
    return;
  }

  const uint32_t ps_handle = LoadBeU32(rex::memory::GuestPtr(base, dev + kDevPixelShaderOffset));
  const NativeShaderKind kind = Classify2DShader(ps_handle, ReadKnown2DShaders(base));
  if (kind == NativeShaderKind::kUnknown) {
    if ((stride % 4u) != 0u || (stride >> 2u) == 0u || (stride >> 2u) > 255u) {
      return;
    }
    const uint8_t override_stride_dwords = static_cast<uint8_t>(stride >> 2u);
    const std::span<const std::byte> phys_span = AcquirePhysMemSpanLocked(state);
    const size_t saved_const_pool = state.current_d3d.const_pool.size();
    bool has_decl = false;
    if (!PopulateDraw3DStateLocked(state, base, dev, override_stride_dwords, phys_span,
                                   state.pending_draw.draw3d, has_decl, true)) {
      RollbackConstPoolLocked(state, saved_const_pool);
      return;
    }
    state.pending_draw.active = true;
    state.pending_draw.is_3d = true;
    state.pending_draw.has_decl = has_decl;
    state.pending_draw.prim_type = prim_type;
    state.pending_draw.vertex_count = vertex_count;
    state.pending_draw.stride = stride;
    state.pending_draw.vertex_ptr = vertex_ptr;
    g_pending_immediate_draw_active.store(true, std::memory_order_release);
    return;
  }

  Draw2DCmd cmd{};
  cmd.shader_kind = kind;

  const uint32_t blend_flags =
      LoadBeU32(rex::memory::GuestPtr(base, dev + kDevBlendAndPresentFlagsOffset));
  const uint32_t rb_blend0 =
      LoadBeU32(rex::memory::GuestPtr(base, dev + kDevRbBlendControl0Offset));
  const uint32_t rb_cmask = LoadBeU32(rex::memory::GuestPtr(base, dev + kDevRbColorMaskOffset));
  cmd.blend_key = DecodeBlendState(blend_flags, rb_blend0, rb_cmask);

  for (uint32_t i = 0u; i < 4u; ++i) {
    cmd.blend_factor[i] =
        LoadBeF32(rex::memory::GuestPtr(base, dev + kDevRbBlendRedOffset + i * 4u));
  }

  const uint32_t rb_colorctrl =
      LoadBeU32(rex::memory::GuestPtr(base, dev + kDevRbColorControlOffset));
  const float alpha_ref = LoadBeF32(rex::memory::GuestPtr(base, dev + kDevRbAlphaRefOffset));
  cmd.alpha_test[0] = (rb_colorctrl & 8u) != 0u ? 1.0f : 0.0f;
  cmd.alpha_test[1] = static_cast<float>(rb_colorctrl & 7u);
  cmd.alpha_test[2] = alpha_ref;
  cmd.alpha_test[3] = 0.0f;

  if (kind == NativeShaderKind::kBlit8Bit) {
    cmd.mode_flags[0] = 1u;
    cmd.mode_flags[1] = 0u;
  } else if (kind == NativeShaderKind::kBlit8BitScreen) {
    cmd.mode_flags[0] = 1u;
    cmd.mode_flags[1] = 1u;
  }

  if (kind == NativeShaderKind::kYuvVideo) {
    cmd.mvp_rows[0] = 1.0f;
    cmd.mvp_rows[5] = 1.0f;
    cmd.mvp_rows[10] = 1.0f;
    cmd.mvp_rows[15] = 1.0f;
    cmd.uv_scale[0] = 1.0f;
    cmd.uv_scale[1] = 1.0f;
  } else {
    const uint32_t mvp_base = dev + kDevVsConstantsOffset + kVsConstMvpStart * kVsConstStrideBytes;
    const uint8_t* mvp_ptr = rex::memory::GuestPtr(base, mvp_base);
    for (uint32_t i = 0u; i < 16u; ++i) {
      cmd.mvp_rows[i] = LoadBeF32(mvp_ptr + i * 4u);
    }
    const uint32_t uv_base = dev + kDevVsConstantsOffset + kVsConstUvScale * kVsConstStrideBytes;
    const uint8_t* uv_ptr = rex::memory::GuestPtr(base, uv_base);
    for (uint32_t i = 0u; i < 4u; ++i) {
      cmd.uv_scale[i] = LoadBeF32(uv_ptr + i * 4u);
    }
    if (cmd.uv_scale[0] == 0.0f && cmd.uv_scale[1] == 0.0f) {
      cmd.uv_scale[0] = 1.0f;
      cmd.uv_scale[1] = 1.0f;
      cmd.uv_scale[2] = 0.0f;
      cmd.uv_scale[3] = 0.0f;
    }
  }

  const uint8_t* vp_ptr = rex::memory::GuestPtr(base, dev + kDevViewportOffset);
  cmd.viewport[0] = static_cast<float>(LoadBeU32(vp_ptr + 0u));
  cmd.viewport[1] = static_cast<float>(LoadBeU32(vp_ptr + 4u));
  cmd.viewport[2] = static_cast<float>(LoadBeU32(vp_ptr + 8u));
  cmd.viewport[3] = static_cast<float>(LoadBeU32(vp_ptr + 12u));
  cmd.viewport[4] = LoadBeF32(vp_ptr + 16u);
  cmd.viewport[5] = LoadBeF32(vp_ptr + 20u);

  cmd.scissor_enabled =
      LoadBeU32(rex::memory::GuestPtr(base, dev + kDevScissorTestEnableOffset)) != 0u;
  const uint8_t* scissor_ptr = rex::memory::GuestPtr(base, dev + kDevScissorRectOffset);
  for (uint32_t i = 0u; i < 4u; ++i) {
    cmd.scissor[i] = LoadBeI32(scissor_ptr + i * 4u);
  }

  cmd.guest_rt_w = state.current_rt_w;
  cmd.guest_rt_h = state.current_rt_h;

  const uint32_t sampler_count = SamplerCountForShader(kind);
  if (sampler_count > 0u) {
    DrainPhysicalWriteWatchesLocked(state);
  }
  const std::span<const std::byte> phys_span =
      sampler_count > 0u ? AcquirePhysMemSpanLocked(state) : std::span<const std::byte>{};
  for (uint32_t s = 0u; s < sampler_count; ++s) {
    const uint32_t tex_addr =
        LoadBeU32(rex::memory::GuestPtr(base, dev + kDevTexturesOffset + s * 4u));
    const uint8_t* fetch_ptr =
        rex::memory::GuestPtr(base, dev + kDevTextureFetchOffset + s * kTextureFetchStrideBytes);
    uint32_t fetch[6] = {};
    for (uint32_t d = 0u; d < 6u; ++d) {
      fetch[d] = LoadBeU32(fetch_ptr + d * 4u);
    }
    cmd.samplers[s] = DecodeSamplerKey(fetch[0], fetch[3], 0u, false);
    if (tex_addr != 0u && state.rt_alias_addrs.contains(tex_addr)) {
      // Host RT aliases are already linear RGBA8_UNORM; keep identity swizzle to avoid double R/B swap.
      state.frame_referenced_rt_addrs.insert(tex_addr);
      cmd.tex_rt_aliases[s] = tex_addr;
      cmd.tex_keys[s] = 0u;
      cmd.swizzles[s][0] = 0u;
      cmd.swizzles[s][1] = 1u;
      cmd.swizzles[s][2] = 2u;
      cmd.swizzles[s][3] = 3u;
    } else if (tex_addr != 0u) {
      for (uint32_t c = 0u; c < 4u; ++c) {
        cmd.swizzles[s][c] = DecodeSwizzleChannel(fetch[3], c);
      }
      DecodedTextureInfo info{};
      if (DescribeGuestTextureCachedLocked(state, fetch, &info)) {
        const uint32_t base_flush = ReadTexBaseFlush(state, base, tex_addr, s, "2d");
        const bool dirty =
            state.dirty_tex_addrs.contains(tex_addr) || (base_flush != kTexBaseFlushCleanValue);
        uint32_t effective_mip_phys_base = info.mip_phys_base;
        auto tex_it = state.uploaded_tex_keys.find(info.key);
        const bool already_uploaded = (tex_it != state.uploaded_tex_keys.end());
        if ((dirty || !already_uploaded) && !phys_span.empty()) {
          if (dirty && already_uploaded) {
            state.telemetry.dirty_tex_count += 1u;
          }
          if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver(); drv != nullptr) {
            if (info.phys_size_bytes > 0u) {
              drv->WatchPhysicalRange(info.phys_base, info.phys_size_bytes,
                                      /*allow_soft_watch=*/false);
            }
            if (info.mip_phys_base != 0u && info.mip_phys_size_bytes > 0u) {
              drv->WatchPhysicalRange(info.mip_phys_base, info.mip_phys_size_bytes,
                                      /*allow_soft_watch=*/false);
            }
          }
          TextureUploadCmd upload{};
          if (DecodeGuestTextureTimedLocked(state, fetch,
                                            reinterpret_cast<const uint8_t*>(phys_span.data()),
                                            phys_span.size(), &upload, &info)) {
            const uint32_t tex_end = static_cast<uint32_t>(std::min<uint64_t>(
                static_cast<uint64_t>(info.phys_base) + static_cast<uint64_t>(info.phys_size_bytes),
                static_cast<uint64_t>(kPhysicalMemWindowBytes)));
            const uint32_t mip_end =
                (info.mip_phys_base != 0u && info.mip_phys_size_bytes > 0u)
                    ? static_cast<uint32_t>(std::min<uint64_t>(
                          static_cast<uint64_t>(info.mip_phys_base) +
                              static_cast<uint64_t>(info.mip_phys_size_bytes),
                          static_cast<uint64_t>(kPhysicalMemWindowBytes)))
                    : 0u;
            effective_mip_phys_base = info.mip_phys_base;
            UpsertPendingUploadLocked(state, std::move(upload));
            auto [ins_it, inserted] = InsertOrAssignTexKeyLocked(
                state, info.key,
                CachedTexSpan{info.phys_base, info.phys_base, tex_end, info.mip_phys_base,
                              info.mip_phys_base, mip_end, info.mip_count, state.ref_epoch});
            (void)inserted;
            tex_it = ins_it;
            if (info.phys_base != 0u) {
              state.frame_referenced_tex_phys.insert(info.phys_base);
            }
            if (effective_mip_phys_base != 0u) {
              state.frame_referenced_tex_phys.insert(effective_mip_phys_base);
            }
          } else {
            RecordCaptureTexFailure("decode", tex_addr, fetch);
            tex_it = state.uploaded_tex_keys.find(info.key);
          }
          if (state.dirty_tex_addrs.erase(tex_addr) > 0u) {
            ++state.tex_binding_cache_gen;
          }
        } else if (already_uploaded) {
          effective_mip_phys_base = tex_it->second.mip_phys_base;
        }
        cmd.tex_keys[s] = info.key;
        if (info.key != 0u) {
          if (tex_it != state.uploaded_tex_keys.end()) {
            if (tex_it->second.last_ref_epoch != state.ref_epoch) {
              tex_it->second.last_ref_epoch = state.ref_epoch;
              if (info.phys_base != 0u) {
                state.frame_referenced_tex_phys.insert(info.phys_base);
              }
              if (effective_mip_phys_base != 0u) {
                state.frame_referenced_tex_phys.insert(effective_mip_phys_base);
              }
            }
          } else {
            if (info.phys_base != 0u) {
              state.frame_referenced_tex_phys.insert(info.phys_base);
            }
            if (effective_mip_phys_base != 0u) {
              state.frame_referenced_tex_phys.insert(effective_mip_phys_base);
            }
          }
        }
      } else {
        RecordCaptureTexFailure("describe", tex_addr, fetch);
      }
    }
  }

  state.pending_draw.active = true;
  state.pending_draw.is_3d = false;
  state.pending_draw.has_decl = false;
  state.pending_draw.prim_type = prim_type;
  state.pending_draw.vertex_count = vertex_count;
  state.pending_draw.stride = stride;
  state.pending_draw.vertex_ptr = vertex_ptr;
  state.pending_draw.cmd = cmd;
  g_pending_immediate_draw_active.store(true, std::memory_order_release);
}

void CaptureDrawIndexedVerticesBefore(uint8_t* base, uint32_t dev) {
  (void)dev;
  if (!g_pending_immediate_draw_active.load(std::memory_order_acquire)) {
    return;
  }
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
}

void CaptureDrawIndexedVerticesAfter(uint8_t* base,
                                     uint32_t dev,
                                     uint32_t prim_type,
                                     uint32_t start_index,
                                     uint32_t index_count) {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  if (IsSuppressingDrawsLocked(state) || base == nullptr || rex::savestate::IsGpuDiscardActive() ||
      dev == 0u || index_count == 0u) {
    return;
  }
  if (state.fur_filter_active) {
    const uint32_t shell_idx = state.fur_shell_index++;
    if (!ShouldEmitNativeFurShell(state.fur_filter_mode, shell_idx)) {
      return;
    }
  }
  const uint8_t* dev_ptr = rex::memory::GuestPtr(base, dev);
  const uint32_t ib_ptr = LoadBeU32(dev_ptr + kDevIndexBufferOffset);
  if (ib_ptr == 0u) {
    return;
  }
  const std::span<const std::byte> phys_span = AcquirePhysMemSpanLocked(state);
  if (phys_span.empty()) {
    return;
  }
  DrainPhysicalWriteWatchesLocked(state);

  const uint8_t* ib_obj_ptr = rex::memory::GuestPtr(base, ib_ptr);
  const uint32_t ib_common = LoadBeU32(ib_obj_ptr + kResCommonOffset);
  const uint32_t ib_addr = LoadBeU32(ib_obj_ptr + kResIbAddressOffset);
  const bool is_32bit = (ib_common & kIbCommon32BitFlag) != 0u;
  const uint32_t ib_phys = GuestVaToPhys(ib_addr);
  const uint64_t idx_bytes = is_32bit ? 4ull : 2ull;
  const uint64_t ib_start_byte =
      static_cast<uint64_t>(ib_phys) + static_cast<uint64_t>(start_index) * idx_bytes;
  const uint64_t ib_span_bytes = static_cast<uint64_t>(index_count) * idx_bytes;
  if (ib_start_byte >= phys_span.size() || ib_span_bytes > phys_span.size() - ib_start_byte) {
    return;
  }

  const uint32_t pa_su_sc_mode_cntl = LoadBeU32(dev_ptr + kDevPaSuScModeCntlOffset);
  const bool reset_enabled = (pa_su_sc_mode_cntl & kPaSuScModeCntlPrimResetEnableBit) != 0u;
  const uint32_t reset_index = LoadBeU32(dev_ptr + kDevVgtMultiPrimResetOffset);
  const uint8_t ib_flags =
      static_cast<uint8_t>((is_32bit ? 1u : 0u) | (reset_enabled ? 2u : 0u));

  const uint8_t* phys_bytes = reinterpret_cast<const uint8_t*>(phys_span.data());
  bool used_streaming_ib = false;
  bool streaming_ib_cap_fallback = false;
  uint32_t inline_ib_first = 0u;
  uint32_t inline_ib_count = 0u;
  NativePrimTopology streaming_topo = NativePrimTopology::kTriangleList;
  std::vector<uint32_t> fallback_expanded;
  uint64_t ib_key = 0u;
  CachedIbEntry ib_entry{};
  bool ib_watched_new = false;
  bool ib_cache_hit = false;

  const uint32_t ib_cache_idx =
      ((ib_phys >> 4u) ^ (start_index * 0x9E3779B1u) ^ (index_count * 0x85EBCA77u) ^
       (prim_type << 3u) ^ static_cast<uint32_t>(ib_flags)) &
      (kBufHitCacheSize - 1u);
  IbHitCacheEntry& ib_ce = state.ib_hit_cache[ib_cache_idx];
  if (ib_ce.cache_gen == state.buf_cache_gen && ib_ce.ib_phys == ib_phys &&
      ib_ce.start_index == start_index && ib_ce.index_count == index_count &&
      ib_ce.prim_type == prim_type && ib_ce.reset_index == reset_index &&
      ib_ce.flags == ib_flags) {
    if (ib_ce.expanded_count == 0u) {
      return;
    }
    if (ib_ce.last_ref_epoch != state.ref_epoch) {
      ib_ce.last_ref_epoch = state.ref_epoch;
      if (auto ib_it = state.uploaded_ib_keys.find(ib_ce.ib_key);
          ib_it != state.uploaded_ib_keys.end()) {
        ib_it->second.last_ref_epoch = state.ref_epoch;
      }
      if (ib_phys != 0u) {
        state.frame_referenced_ib_phys.insert(ib_phys);
      }
    }
    ib_key = ib_ce.ib_key;
    ib_entry.expanded_count = ib_ce.expanded_count;
    ib_entry.topology = ib_ce.topology;
    ib_cache_hit = true;
  }

  if (!ib_cache_hit && ib_phys != 0u && ib_span_bytes > 0u &&
      ib_span_bytes <= kMaxStreamingIbBytes && !state.streaming_ib_phys.empty()) {
    if (auto sit = state.streaming_ib_phys.find(ib_phys); sit != state.streaming_ib_phys.end()) {
      StreamingIbEntry& sentry = sit->second;
      sentry.last_used_frame = state.frame_counter;
      const uint32_t span_u32 = static_cast<uint32_t>(ib_span_bytes);
      const uint32_t start_u32 = static_cast<uint32_t>(ib_start_byte);
      if ((state.frame_counter & 15u) == 0u && sentry.last_hash_frame != state.frame_counter) {
        const uint64_t content_hash = HashBufferBytes64(phys_bytes + ib_start_byte, span_u32);
        if (sentry.last_hash_frame != std::numeric_limits<uint64_t>::max() &&
            sentry.last_hash_start == start_u32 && sentry.last_byte_size == span_u32 &&
            sentry.last_content_hash == content_hash) {
          if (sentry.unchanged_frames < std::numeric_limits<uint16_t>::max()) {
            ++sentry.unchanged_frames;
          }
        } else {
          sentry.unchanged_frames = 0u;
        }
        sentry.last_hash_start = start_u32;
        sentry.last_content_hash = content_hash;
        sentry.last_byte_size = span_u32;
        sentry.last_hash_frame = state.frame_counter;
      }

      const StreamingIbSliceKey skey{
          ib_phys,
          start_index,
          index_count,
          prim_type,
          reset_index,
          ib_flags,
      };
      bool reused = false;
      if (auto prev_it = state.frame_streaming_ib_slices.find(skey);
          prev_it != state.frame_streaming_ib_slices.end()) {
        const StreamingIbSliceVal& prev = prev_it->second;
        if (prev.raw_size == span_u32 &&
            prev.raw_offset <= state.frame_streaming_ib_raw.size() &&
            prev.raw_size <= state.frame_streaming_ib_raw.size() - prev.raw_offset &&
            std::memcmp(state.frame_streaming_ib_raw.data() + prev.raw_offset,
                        phys_bytes + ib_start_byte, span_u32) == 0) {
          inline_ib_first = prev.inline_first;
          inline_ib_count = prev.inline_count;
          streaming_topo = prev.topology;
          reused = true;
        } else {
          sentry.unchanged_frames = 0u;
        }
      }
      if (reused) {
        if (inline_ib_count == 0u) {
          return;
        }
        used_streaming_ib = true;
      } else {
        NativePrimTopology topo = NativePrimTopology::kTriangleList;
        std::vector<uint32_t> expanded;
        if (!ExpandGuestIndicesToNativeList(prim_type, is_32bit, reset_enabled, reset_index,
                                            start_index, index_count, phys_bytes + ib_phys,
                                            phys_span.size() - ib_phys, &topo, expanded) ||
            expanded.empty()) {
          return;
        }
        auto& inline_ib = state.current_d3d.inline_indices;
        if (inline_ib.size() <= kMaxInlineIbFrameIndices &&
            expanded.size() <= kMaxInlineIbFrameIndices - inline_ib.size()) {
          inline_ib_first = static_cast<uint32_t>(inline_ib.size());
          inline_ib_count = static_cast<uint32_t>(expanded.size());
          streaming_topo = topo;
          inline_ib.insert(inline_ib.end(), expanded.begin(), expanded.end());
          if (state.frame_streaming_ib_raw.size() <= kMaxStreamingIbRawBytes &&
              span_u32 <= kMaxStreamingIbRawBytes - state.frame_streaming_ib_raw.size()) {
            const uint32_t raw_off = static_cast<uint32_t>(state.frame_streaming_ib_raw.size());
            state.frame_streaming_ib_raw.insert(state.frame_streaming_ib_raw.end(),
                                                phys_bytes + ib_start_byte,
                                                phys_bytes + ib_start_byte + span_u32);
            state.frame_streaming_ib_slices[skey] = StreamingIbSliceVal{
                inline_ib_first, inline_ib_count, streaming_topo, raw_off, span_u32};
          }
          used_streaming_ib = true;
        } else {
          streaming_ib_cap_fallback = true;
          streaming_topo = topo;
          fallback_expanded = std::move(expanded);
        }
      }
    }
  }

  if (!ib_cache_hit && !used_streaming_ib) {
    const uint64_t ib_base_key =
        ComputeIbKey(ib_phys, start_index, index_count, is_32bit, prim_type, reset_enabled, reset_index);
    if (streaming_ib_cap_fallback) {
      // Unique per-draw fallback key: bypass uploaded_ib_keys lookup/insert so mid-frame
      // mutations under inline-cap overflow never collide or silently reuse stale data.
      ib_key = ApplyBufVersion(ib_base_key, state.next_buf_version++);
      BufferUploadCmd up{};
      up.key = ib_key;
      up.phys_addr = ib_phys;
      up.is_index = true;
      up.data.resize(fallback_expanded.size() * sizeof(uint32_t));
      std::memcpy(up.data.data(), fallback_expanded.data(), up.data.size());
      UpsertPendingBufUploadLocked(state, std::move(up));

      ib_entry.phys_base = ib_phys;
      ib_entry.start = static_cast<uint32_t>(ib_start_byte);
      ib_entry.end = static_cast<uint32_t>(ib_start_byte + ib_span_bytes);
      ib_entry.base_key = ib_base_key;
      ib_entry.expanded_count = static_cast<uint32_t>(fallback_expanded.size());
      ib_entry.topology = streaming_topo;
      ib_entry.last_ref_epoch = state.ref_epoch;
      if (ib_phys != 0u) {
        state.frame_referenced_ib_phys.insert(ib_phys);
        state.pending_post_evict_ib_phys.insert(ib_phys);
      }
    } else {
      uint64_t ib_version = 0u;
      if (!state.active_ib_version.empty()) {
        if (auto vit = state.active_ib_version.find(ib_base_key);
            vit != state.active_ib_version.end()) {
          ib_version = vit->second.version;
        }
      }
      ib_key = ApplyBufVersion(ib_base_key, ib_version);
      auto ib_it = state.uploaded_ib_keys.find(ib_key);
      if (ib_it != state.uploaded_ib_keys.end()) {
        ib_entry = ib_it->second;
        if (ib_entry.expanded_count == 0u) {
          return;
        }
        if (ib_it->second.last_ref_epoch != state.ref_epoch) {
          ib_it->second.last_ref_epoch = state.ref_epoch;
          if (ib_phys != 0u) {
            state.frame_referenced_ib_phys.insert(ib_phys);
          }
        }
      } else {
        if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver();
            drv != nullptr && ib_span_bytes > 0u) {
          const uint32_t ib_watch_bytes = static_cast<uint32_t>(ib_span_bytes);
          drv->WatchPhysicalRange(static_cast<uint32_t>(ib_start_byte), ib_watch_bytes,
                                  ShouldAllowSoftWatchForBuffer(ib_watch_bytes));
          ib_watched_new = true;
        }
        NativePrimTopology topo = NativePrimTopology::kTriangleList;
        std::vector<uint32_t> expanded;
        if (!ExpandGuestIndicesToNativeList(prim_type, is_32bit, reset_enabled, reset_index,
                                            start_index, index_count, phys_bytes + ib_phys,
                                            phys_span.size() - ib_phys, &topo, expanded) ||
            expanded.empty()) {
          return;
        }
        BufferUploadCmd up{};
        up.key = ib_key;
        up.phys_addr = ib_phys;
        up.is_index = true;
        up.data.resize(expanded.size() * sizeof(uint32_t));
        std::memcpy(up.data.data(), expanded.data(), up.data.size());
        UpsertPendingBufUploadLocked(state, std::move(up));

        ib_entry.phys_base = ib_phys;
        ib_entry.start = static_cast<uint32_t>(ib_start_byte);
        ib_entry.end = static_cast<uint32_t>(ib_start_byte + ib_span_bytes);
        ib_entry.base_key = ib_base_key;
        ib_entry.expanded_count = static_cast<uint32_t>(expanded.size());
        ib_entry.topology = topo;
        ib_entry.last_ref_epoch = state.ref_epoch;
        EmplaceOrAssignIbKeyLocked(state, ib_key, ib_entry);
        if (ib_phys != 0u) {
          state.recent_soft_evicted_ibs.erase(ib_phys);
          state.frame_referenced_ib_phys.insert(ib_phys);
        }
      }
      ib_ce.cache_gen = state.buf_cache_gen;
      ib_ce.last_ref_epoch = state.ref_epoch;
      ib_ce.ib_phys = ib_phys;
      ib_ce.start_index = start_index;
      ib_ce.index_count = index_count;
      ib_ce.prim_type = prim_type;
      ib_ce.reset_index = reset_index;
      ib_ce.flags = ib_flags;
      ib_ce.ib_key = ib_key;
      ib_ce.expanded_count = ib_entry.expanded_count;
      ib_ce.topology = ib_entry.topology;
    }
  }

  const size_t saved_const_pool = state.current_d3d.const_pool.size();
  const uint32_t draw_idx = static_cast<uint32_t>(state.current_d3d.draws_3d.size());
  Draw3DCmd& draw = state.current_d3d.draws_3d.emplace_back();
  bool has_decl = false;
  if (!PopulateDraw3DStateLocked(state, base, dev, 0u, phys_span, draw, has_decl,
                                 /*drain_watches=*/ib_watched_new)) {
    state.current_d3d.draws_3d.pop_back();
    RollbackConstPoolLocked(state, saved_const_pool);
    return;
  }
  draw.indx_offset = 0;
  draw.is_indexed = true;
  if (used_streaming_ib) {
    draw.ib_cache_key = 0u;
    draw.inline_ib_first = inline_ib_first;
    draw.inline_ib_count = inline_ib_count;
    draw.index_count = inline_ib_count;
    draw.topology = streaming_topo;
  } else {
    draw.ib_cache_key = ib_key;
    draw.index_count = ib_entry.expanded_count;
    draw.topology = ib_entry.topology;
  }

  state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, draw_idx});
}

void CaptureDrawVerticesAutoIndexBefore(uint8_t* base, uint32_t dev) {
  (void)dev;
  if (!g_pending_immediate_draw_active.load(std::memory_order_acquire)) {
    return;
  }
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
}

void CaptureDrawVerticesAutoIndexAfter(uint8_t* base,
                                       uint32_t dev,
                                       uint32_t prim_type,
                                       uint32_t vertex_count) {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  if (IsSuppressingDrawsLocked(state) || base == nullptr || rex::savestate::IsGpuDiscardActive() ||
      dev == 0u || vertex_count == 0u) {
    return;
  }
  const std::span<const std::byte> phys_span = AcquirePhysMemSpanLocked(state);
  const size_t saved_const_pool = state.current_d3d.const_pool.size();
  const uint32_t draw_idx = static_cast<uint32_t>(state.current_d3d.draws_3d.size());
  Draw3DCmd& draw = state.current_d3d.draws_3d.emplace_back();
  bool has_decl = false;
  if (!PopulateDraw3DStateLocked(state, base, dev, 0u, phys_span, draw, has_decl, true)) {
    state.current_d3d.draws_3d.pop_back();
    RollbackConstPoolLocked(state, saved_const_pool);
    return;
  }
  draw.indx_offset = 0;

  if (prim_type == kPrimTriangleList) {
    draw.is_indexed = false;
    draw.topology = NativePrimTopology::kTriangleList;
    draw.vertex_count = vertex_count;
  } else if (prim_type == kPrimLineList) {
    draw.is_indexed = false;
    draw.topology = NativePrimTopology::kLineList;
    draw.vertex_count = vertex_count;
  } else if (prim_type == kPrimPointList) {
    draw.is_indexed = false;
    draw.topology = NativePrimTopology::kPointList;
    draw.vertex_count = vertex_count;
  } else {
    NativePrimTopology topo = NativePrimTopology::kTriangleList;
    std::vector<uint32_t> indices;
    if (!BuildAutoIndexList(prim_type, vertex_count, &topo, indices) || indices.empty()) {
      state.current_d3d.draws_3d.pop_back();
      RollbackConstPoolLocked(state, saved_const_pool);
      return;
    }
    auto& inline_ib = state.current_d3d.inline_indices;
    draw.is_indexed = true;
    draw.topology = topo;
    draw.inline_ib_first = static_cast<uint32_t>(inline_ib.size());
    draw.inline_ib_count = static_cast<uint32_t>(indices.size());
    draw.index_count = draw.inline_ib_count;
    inline_ib.insert(inline_ib.end(), indices.begin(), indices.end());
  }

  state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, draw_idx});
}

void CaptureResolve(uint8_t* base,
                    uint32_t dev,
                    uint32_t flags,
                    uint32_t src_rect_addr,
                    uint32_t dest_tex_addr,
                    uint32_t dest_point_addr,
                    uint32_t clear_color_addr,
                    float clear_z,
                    uint32_t clear_stencil) {
  if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver(); drv != nullptr && !drv->HasSurface()) {
    return;
  }
  bool check_chunk_flush = false;
  {
    CaptureState& state = GetState();
    std::lock_guard<std::mutex> lock(state.mutex);
    FlushPendingImmediateDrawLocked(state, base);
    if (state.suppress_tiling_resolves || state.suppress_resolve_count > 0u || base == nullptr ||
        rex::savestate::IsGpuDiscardActive() || dest_tex_addr == 0u) {
      return;
    }
    const uint32_t target_type = flags & kResolveTargetTypeMask;
    const bool is_depth = (target_type == kResolveTargetDepth);
    if (!is_depth && target_type > 3u) {
      return;
    }

    ResolveCmd res{};
    res.dest_tex_addr = dest_tex_addr;
    res.is_depth = is_depth;
    res.src_rt_w = (is_depth || !state.has_color_rt) ? state.current_ds_w : state.current_rt_w;
    res.src_rt_h = (is_depth || !state.has_color_rt) ? state.current_ds_h : state.current_rt_h;
    ReadGuestTexDims(base, dest_tex_addr, res.dest_w, res.dest_h);
    if (src_rect_addr != 0u) {
      const uint8_t* rect_ptr = rex::memory::GuestPtr(base, src_rect_addr);
      res.has_src_rect = true;
      for (uint32_t i = 0u; i < 4u; ++i) {
        res.src_rect[i] = LoadBeI32(rect_ptr + i * 4u);
      }
    }
    if (dest_point_addr != 0u) {
      const uint8_t* pt_ptr = rex::memory::GuestPtr(base, dest_point_addr);
      res.has_dest_point = true;
      res.dest_point[0] = LoadBeI32(pt_ptr + 0u);
      res.dest_point[1] = LoadBeI32(pt_ptr + 4u);
    }

    if ((flags & kResolveClearMask) != 0u && dev != 0u) {
      const uint32_t rb_bc_control =
          LoadBeU32(rex::memory::GuestPtr(base, dev + kDevRbBcControlOffset));
      if ((rb_bc_control & kRbBcControlSkipResolveClearBit) == 0u) {
        res.clear_flags = (((flags & kResolveClearColorBit) != 0u) ? kClearColorMask : 0u) |
                          (((flags & kResolveClearDepthStencilBit) != 0u) ? kClearDepthStencilMask
                                                                          : 0u);
        LoadClearColor(base, clear_color_addr, res.clear_color);
        res.clear_depth = clear_z;
        res.clear_stencil = clear_stencil;
      }
    }

    state.known_rt_addrs.insert(dest_tex_addr);
    state.frame_referenced_rt_addrs.insert(dest_tex_addr);
    if (is_depth) {
      state.depth_alias_addrs.insert(dest_tex_addr);
      state.rt_alias_addrs.erase(dest_tex_addr);
    } else {
      const uint32_t dest_fetch3 =
          LoadBeU32(rex::memory::GuestPtr(base, dest_tex_addr + kTexFetch3Offset));
      const bool copy_dest_swap = (DecodeSwizzleChannel(dest_fetch3, 0u) != 0u);
      state.rt_alias_addrs[dest_tex_addr] = copy_dest_swap;
      state.depth_alias_addrs.erase(dest_tex_addr);
    }
    state.dirty_tex_addrs.erase(dest_tex_addr);
    ++state.tex_binding_cache_gen;
    res.offscreen_scale_pct = ActiveOffscreenScalePctLocked(state);

    const uint32_t res_idx = static_cast<uint32_t>(state.current_frame.resolves.size());
    state.current_frame.resolves.push_back(res);
    state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, res_idx});
    check_chunk_flush = (state.chunks_emitted_this_frame < kMaxMidFrameChunksPerFrame &&
                         state.current_d3d.draws_3d.size() >= kMidFrameChunkMinDraws);
  }
  if (check_chunk_flush) {
    MaybeFlushMidFrameChunk(base);
  }
}

bool CaptureSetSuppressInternalClears(bool suppress) {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  const bool prev = state.suppress_internal_clears;
  state.suppress_internal_clears = suppress;
  return prev;
}

CaptureLowSpecOptions CaptureGetLowSpecOptions() noexcept {
  CaptureLowSpecOptions opts{};
  opts.shadows = g_low_spec_shadows.load(std::memory_order_relaxed);
  opts.dof = g_low_spec_dof.load(std::memory_order_relaxed);
  opts.bloom = g_low_spec_bloom.load(std::memory_order_relaxed);
  opts.fur_mode = g_low_spec_fur.load(std::memory_order_relaxed);
  opts.reflections_mode = g_low_spec_reflections.load(std::memory_order_relaxed);
  opts.shadow_scale_pct = g_low_spec_shadow_scale.load(std::memory_order_relaxed);
  return opts;
}

void CapturePushSuppressDraws(bool suppress_resolves) noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  PushSuppressDrawsLocked(state, suppress_resolves);
}

void CapturePopSuppressDraws() noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  PopSuppressDrawsLocked(state);
}

void CapturePushOffscreenScalePct(uint16_t scale_pct) noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  PushOffscreenScaleLocked(state, scale_pct);
}

void CapturePopOffscreenScalePct() noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  PopOffscreenScaleLocked(state);
}

void CaptureBeginShadowPassSuppression(uint8_t* base) {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  ++state.shadow_pass_suppress_depth;
  PushSuppressDrawsLocked(state, false);
}

void CaptureEndShadowPassSuppression() noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  if (state.shadow_pass_suppress_depth == 0u) {
    return;
  }
  --state.shadow_pass_suppress_depth;
  PopSuppressDrawsLocked(state);
}

void CaptureBeginShadowPassScale(uint16_t scale_pct) noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  ++state.shadow_pass_scale_depth;
  PushOffscreenScaleLocked(state, scale_pct);
}

void CaptureEndShadowPassScale() noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  if (state.shadow_pass_scale_depth == 0u) {
    return;
  }
  --state.shadow_pass_scale_depth;
  PopOffscreenScaleLocked(state);
}

void CaptureBeginReflectionPass(uint8_t* base, bool suppress_draws, uint16_t scale_pct) {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  const bool apply_scale = (scale_pct != 100u);
  if (state.reflection_pass_depth < 64u) {
    const uint64_t bit = uint64_t{1u} << state.reflection_pass_depth;
    if (suppress_draws) {
      state.reflection_suppress_mask |= bit;
    } else {
      state.reflection_suppress_mask &= ~bit;
    }
    if (apply_scale) {
      state.reflection_scale_mask |= bit;
    } else {
      state.reflection_scale_mask &= ~bit;
    }
  }
  ++state.reflection_pass_depth;
  if (suppress_draws) {
    PushSuppressDrawsLocked(state, false);
  }
  if (apply_scale) {
    PushOffscreenScaleLocked(state, scale_pct);
  }
}

void CaptureEndReflectionPass() noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  if (state.reflection_pass_depth == 0u) {
    return;
  }
  --state.reflection_pass_depth;
  if (state.reflection_pass_depth < 64u) {
    const uint64_t bit = uint64_t{1u} << state.reflection_pass_depth;
    if ((state.reflection_suppress_mask & bit) != 0u) {
      state.reflection_suppress_mask &= ~bit;
      PopSuppressDrawsLocked(state);
    }
    if ((state.reflection_scale_mask & bit) != 0u) {
      state.reflection_scale_mask &= ~bit;
      PopOffscreenScaleLocked(state);
    }
  }
}

void CaptureSetFurShellFilter(bool active, int32_t fur_mode) noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  if (active) {
    state.fur_filter_active = true;
    state.fur_filter_mode = NormalizeNativeFurMode(fur_mode);
    state.fur_shell_index = 0u;
  } else {
    state.fur_filter_active = false;
    state.fur_filter_mode = 2;
    state.fur_shell_index = 0u;
  }
}

void CaptureEnsurePostDofTargetPopulated(uint8_t* base) {
  if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver(); drv != nullptr && !drv->HasSurface()) {
    return;
  }
  if (base == nullptr || rex::savestate::IsGpuDiscardActive()) {
    return;
  }
  // When gfx_RunPostProcessPassesByMask ran (mask != 0), g_d3d_SavedRenderTarget already holds
  // this frame's scene copy; only when mask == 0 did DoF alone set resolveBeforePostPasses = 1.
  const uint32_t post_mask = LoadBeU32(rex::memory::GuestPtr(base, kGlobalPostPassRequestWord0));
  if (post_mask != 0u) {
    return;
  }
  const uint32_t screen_idx =
      LoadBeU32(rex::memory::GuestPtr(base, kGlobalScreenTextureIndex)) & 1u;
  const uint32_t screen_tex =
      LoadBeU32(rex::memory::GuestPtr(base, kGlobalScreenTextures + screen_idx * 4u));
  if (screen_tex == 0u) {
    return;
  }

  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  if (IsSuppressingDrawsLocked(state) || !state.has_color_rt || state.current_rt_w == 0u ||
      state.current_rt_h == 0u || !state.rt_alias_addrs.contains(screen_tex)) {
    return;
  }

  const uint32_t first_vtx = static_cast<uint32_t>(state.current_frame.vertices.size());
  constexpr Native2DVertex kQuadVerts[6] = {
      {{-1.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
      {{1.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, 0.0f}},
      {{-1.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.0f, 1.0f}, {0.0f, 0.0f}},
      {{1.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, 0.0f}},
      {{1.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f}, {0.0f, 0.0f}},
      {{-1.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.0f, 1.0f}, {0.0f, 0.0f}},
  };
  state.current_frame.vertices.insert(state.current_frame.vertices.end(), kQuadVerts,
                                      kQuadVerts + 6);

  Draw2DCmd cmd{};
  cmd.shader_kind = NativeShaderKind::kBlitTextured;
  cmd.blend_key = NativeBlendKey{};
  cmd.first_vertex = first_vtx;
  cmd.vertex_count = 6u;
  cmd.mvp_rows[0] = 1.0f;
  cmd.mvp_rows[5] = 1.0f;
  cmd.mvp_rows[10] = 1.0f;
  cmd.mvp_rows[15] = 1.0f;
  cmd.uv_scale[0] = 1.0f;
  cmd.uv_scale[1] = 1.0f;
  cmd.tex_rt_aliases[0] = screen_tex;
  cmd.samplers[0] = NativeSamplerKey{2u, 2u, 2u, 0u, 0u, 2u, 0u, 0u, 0u};
  cmd.swizzles[0][0] = 0u;
  cmd.swizzles[0][1] = 1u;
  cmd.swizzles[0][2] = 2u;
  cmd.swizzles[0][3] = 3u;
  cmd.guest_rt_w = state.current_rt_w;
  cmd.guest_rt_h = state.current_rt_h;
  cmd.viewport[0] = 0.0f;
  cmd.viewport[1] = 0.0f;
  cmd.viewport[2] = static_cast<float>(state.current_rt_w);
  cmd.viewport[3] = static_cast<float>(state.current_rt_h);
  cmd.viewport[4] = 0.0f;
  cmd.viewport[5] = 1.0f;
  cmd.scissor_enabled = false;

  state.frame_referenced_rt_addrs.insert(screen_tex);
  const uint32_t draw_idx = static_cast<uint32_t>(state.current_frame.draws.size());
  state.current_frame.draws.push_back(cmd);
  state.current_frame.order.push_back(NativeCmdEntry{NativeCmdType::kDraw2D, draw_idx});
}

void CaptureTextureUnlock(uint8_t* base, uint32_t tex_addr) {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  if (base == nullptr || tex_addr == 0u) {
    return;
  }
  const uint32_t common = LoadBeU32(rex::memory::GuestPtr(base, tex_addr + kResCommonOffset));
  const uint32_t res_type = common & kResTypeMask;
  if (res_type == kResTypeTex) {
    state.dirty_tex_addrs.insert(tex_addr);
    state.rt_alias_addrs.erase(tex_addr);
    state.depth_alias_addrs.erase(tex_addr);
    ++state.tex_binding_cache_gen;
  } else if (res_type == kResTypeVb) {
    const uint32_t dw0 = LoadBeU32(rex::memory::GuestPtr(base, tex_addr + kResVbFetchDw0Offset));
    const uint32_t dw1 = LoadBeU32(rex::memory::GuestPtr(base, tex_addr + kResVbFetchDw1Offset));
    const uint32_t phys = GuestVaToPhys(dw0 & ~3u);
    const uint32_t byte_size = dw1 & 0x03FFFFFCu;
    if (byte_size > 0u) {
      InvalidatePhysSpanLocked(state, phys, byte_size);
    }
  } else if (res_type == kResTypeIb) {
    const uint32_t addr = LoadBeU32(rex::memory::GuestPtr(base, tex_addr + kResIbAddressOffset));
    const uint32_t phys = GuestVaToPhys(addr);
    InvalidateIbByPhysLocked(state, phys);
  }
}

void CaptureMemoryProtectChanged(uint8_t* base, uint32_t guest_va, uint32_t region_size) {
  (void)base;
  if (region_size == 0u) {
    return;
  }
  CaptureBumpProtectEpoch();
  if (!IsPhysMappedGuestVa(guest_va)) {
    return;
  }
  const uint32_t phys = GuestVaToPhys(guest_va);
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  InvalidatePhysSpanLocked(state, phys, region_size);
}

void CaptureDestroyD3DResource(uint8_t* base, uint32_t res_addr) {
  if (res_addr != 0u) {
    CaptureBumpProtectEpoch();
  }
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  FlushPendingImmediateDrawLocked(state, base);
  if (base == nullptr || res_addr == 0u) {
    return;
  }
  const uint32_t common = LoadBeU32(rex::memory::GuestPtr(base, res_addr + kResCommonOffset));
  const uint32_t res_type = common & kResTypeMask;
  auto emit_pre_evict = [&](EvictResourceCmd::Kind kind, uint32_t target) {
    if (target == 0u) {
      return;
    }
    state.pending_evictions.push_back(EvictResourceCmd{kind, target, true});
  };

  if ((common & kResSurfaceViewFlag) == 0u && res_type == kResTypeVb) {
    const uint32_t dw0 = LoadBeU32(rex::memory::GuestPtr(base, res_addr + kResVbFetchDw0Offset));
    const uint32_t phys = GuestVaToPhys(dw0 & ~3u);
    if (phys != 0u) {
      if (state.streaming_vb_phys.erase(phys) > 0u) {
        ++state.buf_cache_gen;
      }
      state.vb_dirty_history.erase(phys);
      state.recent_soft_evicted_vbs.erase(phys);
      if (!state.frame_streaming_vb_slices.empty()) {
        for (auto it = state.frame_streaming_vb_slices.begin();
             it != state.frame_streaming_vb_slices.end();) {
          if (it->first.phys == phys) {
            it = state.frame_streaming_vb_slices.erase(it);
          } else {
            ++it;
          }
        }
      }
      const bool referenced = state.frame_referenced_vb_phys.contains(phys) ||
                              state.pending_post_evict_vb_phys.contains(phys);
      if (referenced) {
        for (auto it = state.uploaded_vb_keys.begin(); it != state.uploaded_vb_keys.end();) {
          if (it->second.phys_base == phys) {
            if (it->second.last_ref_epoch == state.ref_epoch ||
                HasPendingBufUploadLocked(state, it->first, false)) {
              state.active_vb_version[it->second.base_key] =
                  ActiveBufVersion{phys, state.next_buf_version++};
              ++state.buf_cache_gen;
            }
            it = EraseVbKeyIterLocked(state, it);
          } else {
            ++it;
          }
        }
        if (state.pending_post_evict_vb_phys.insert(phys).second) {
          state.telemetry.destroy_vb_evicts += 1u;
        }
      } else {
        EraseEntriesForVbPhysLocked(state, phys);
        EraseEntriesForPhys(state.active_vb_version, phys, &state);
        ErasePendingBufUploadsForPhysLocked(state, phys, false);
        emit_pre_evict(EvictResourceCmd::Kind::kVertexBufPhys, phys);
        state.telemetry.destroy_vb_evicts += 1u;
      }
    }
  } else if ((common & kResSurfaceViewFlag) == 0u && res_type == kResTypeIb) {
    const uint32_t addr = LoadBeU32(rex::memory::GuestPtr(base, res_addr + kResIbAddressOffset));
    const uint32_t phys = GuestVaToPhys(addr);
    if (phys != 0u) {
      if (state.streaming_ib_phys.erase(phys) > 0u) {
        ++state.buf_cache_gen;
      }
      state.ib_dirty_history.erase(phys);
      state.recent_soft_evicted_ibs.erase(phys);
      if (!state.frame_streaming_ib_slices.empty()) {
        for (auto it = state.frame_streaming_ib_slices.begin();
             it != state.frame_streaming_ib_slices.end();) {
          if (it->first.phys == phys) {
            it = state.frame_streaming_ib_slices.erase(it);
          } else {
            ++it;
          }
        }
      }
      const bool referenced = state.frame_referenced_ib_phys.contains(phys) ||
                              state.pending_post_evict_ib_phys.contains(phys);
      if (referenced) {
        for (auto it = state.uploaded_ib_keys.begin(); it != state.uploaded_ib_keys.end();) {
          if (it->second.phys_base == phys) {
            if (it->second.last_ref_epoch == state.ref_epoch ||
                HasPendingBufUploadLocked(state, it->first, true)) {
              state.active_ib_version[it->second.base_key] =
                  ActiveBufVersion{phys, state.next_buf_version++};
              ++state.buf_cache_gen;
            }
            it = EraseIbKeyIterLocked(state, it);
          } else {
            ++it;
          }
        }
        if (state.pending_post_evict_ib_phys.insert(phys).second) {
          state.telemetry.destroy_ib_evicts += 1u;
        }
      } else {
        EraseEntriesForIbPhysLocked(state, phys);
        EraseEntriesForPhys(state.active_ib_version, phys, &state);
        ErasePendingBufUploadsForPhysLocked(state, phys, true);
        emit_pre_evict(EvictResourceCmd::Kind::kIndexBufPhys, phys);
        state.telemetry.destroy_ib_evicts += 1u;
      }
    }
  } else if ((common & kResSurfaceViewFlag) == 0u && res_type == kResTypeTex) {
    state.dirty_tex_addrs.erase(res_addr);
    const bool erased_known_rt = state.known_rt_addrs.erase(res_addr) > 0u;
    const bool erased_rt_alias = state.rt_alias_addrs.erase(res_addr) > 0u;
    const bool erased_depth_alias = state.depth_alias_addrs.erase(res_addr) > 0u;
    ++state.tex_binding_cache_gen;
    // Mask to the 512 MB Xbox 360 physical RAM range to match doa4_native_texture.cpp.
    const uint32_t phys_base =
        LoadBeU32(rex::memory::GuestPtr(base, res_addr + kTexFetchBaseAddrOffset)) & 0x1FFFF000u;
    const uint32_t mip_phys_base =
        LoadBeU32(rex::memory::GuestPtr(base, res_addr + kTexFetch5Offset)) & 0x1FFFF000u;
    const bool rt_ref = state.frame_referenced_rt_addrs.contains(res_addr) ||
                        state.pending_post_evict_rt_addrs.contains(res_addr);
    if (erased_known_rt || erased_rt_alias || erased_depth_alias || rt_ref) {
      if (rt_ref) {
        if (state.pending_post_evict_rt_addrs.insert(res_addr).second) {
          state.telemetry.destroy_rt_evicts += 1u;
        }
      } else {
        emit_pre_evict(EvictResourceCmd::Kind::kRtAddr, res_addr);
        state.telemetry.destroy_rt_evicts += 1u;
      }
    }
    const uint32_t tex_evict_target = (phys_base != 0u) ? phys_base : mip_phys_base;
    if (tex_evict_target != 0u) {
      const bool tex_ref = state.frame_referenced_tex_phys.contains(tex_evict_target) ||
                           state.pending_post_evict_tex_phys.contains(tex_evict_target);
      EraseEntriesForTexPhysLocked(state, tex_evict_target);
      if (tex_ref) {
        if (state.pending_post_evict_tex_phys.insert(tex_evict_target).second) {
          state.telemetry.destroy_tex_evicts += 1u;
        }
      } else {
        ErasePendingTexUploadsForPhysLocked(state, tex_evict_target);
        emit_pre_evict(EvictResourceCmd::Kind::kTextureAddr, tex_evict_target);
        state.telemetry.destroy_tex_evicts += 1u;
      }
    }
  } else {
    const bool erased_known_rt = state.known_rt_addrs.erase(res_addr) > 0u;
    const bool erased_rt_alias = state.rt_alias_addrs.erase(res_addr) > 0u;
    const bool erased_depth_alias = state.depth_alias_addrs.erase(res_addr) > 0u;
    if (erased_rt_alias || erased_depth_alias) {
      ++state.tex_binding_cache_gen;
    }
    const bool rt_ref = state.frame_referenced_rt_addrs.contains(res_addr) ||
                        state.pending_post_evict_rt_addrs.contains(res_addr);
    if (erased_known_rt || erased_rt_alias || erased_depth_alias || rt_ref) {
      if (rt_ref) {
        if (state.pending_post_evict_rt_addrs.insert(res_addr).second) {
          state.telemetry.destroy_rt_evicts += 1u;
        }
      } else {
        emit_pre_evict(EvictResourceCmd::Kind::kRtAddr, res_addr);
        state.telemetry.destroy_rt_evicts += 1u;
      }
    }
  }
}

void CaptureSubmitSwap(uint8_t* base, bool gpu_discard_active, uint32_t front_buffer_addr) {
  Doa4NativeGraphicsDriver* drv = ActiveNativeDriver();
  if (drv != nullptr && !drv->HasSurface()) {
    const bool effective_discard = gpu_discard_active || drv->IsGpuDiscardActive();
    drv->OnGuestSwap(effective_discard);
    return;
  }
  const bool effective_discard =
      gpu_discard_active || (drv != nullptr && drv->IsGpuDiscardActive());
  NativeFrameBundle bundle;
  std::vector<TextureUploadCmd> uploads;
  std::vector<BufferUploadCmd> buf_uploads;
  std::vector<EvictResourceCmd> evictions;
  std::unordered_set<uint32_t> post_evicted_tex_phys;
  std::unordered_set<uint32_t> post_evicted_vb_phys;
  std::unordered_set<uint32_t> post_evicted_ib_phys;
  std::unordered_set<uint32_t> post_evicted_rt_addrs;
  {
    CaptureState& state = GetState();
    std::lock_guard<std::mutex> lock(state.mutex);
    FlushPendingImmediateDrawLocked(state, base);
    if (!effective_discard && drv != nullptr) {
      evictions = std::move(state.pending_evictions);
      state.pending_evictions.clear();
      for (uint32_t phys : state.pending_post_evict_tex_phys) {
        if (phys != 0u) {
          evictions.push_back(EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, phys, false});
        }
      }
      for (uint32_t phys : state.pending_post_evict_vb_phys) {
        if (phys != 0u) {
          evictions.push_back(EvictResourceCmd{EvictResourceCmd::Kind::kVertexBufPhys, phys, false});
        }
      }
      for (uint32_t phys : state.pending_post_evict_ib_phys) {
        if (phys != 0u) {
          evictions.push_back(EvictResourceCmd{EvictResourceCmd::Kind::kIndexBufPhys, phys, false});
        }
      }
      for (uint32_t addr : state.pending_post_evict_rt_addrs) {
        if (addr != 0u) {
          evictions.push_back(EvictResourceCmd{EvictResourceCmd::Kind::kRtAddr, addr, false});
        }
      }
      post_evicted_tex_phys = std::move(state.pending_post_evict_tex_phys);
      post_evicted_vb_phys = std::move(state.pending_post_evict_vb_phys);
      post_evicted_ib_phys = std::move(state.pending_post_evict_ib_phys);
      post_evicted_rt_addrs = std::move(state.pending_post_evict_rt_addrs);
      state.pending_post_evict_tex_phys.clear();
      state.pending_post_evict_vb_phys.clear();
      state.pending_post_evict_ib_phys.clear();
      state.pending_post_evict_rt_addrs.clear();
    }
    if (!effective_discard) {
      state.telemetry.CommitFrameSpikes(state.cur_frame_untile_us, state.cur_frame_drain_us,
                                        state.cur_frame_tex_uploads);
    }
    state.cur_frame_untile_us = 0u;
    state.cur_frame_drain_us = 0u;
    state.cur_frame_tex_uploads = 0u;
    bundle.cmds = std::move(state.current_frame);
    bundle.cmds.front_buffer_addr = front_buffer_addr;
    bundle.d3d = std::move(state.current_d3d);
    if (drv != nullptr) {
      NativeFrameBundle recycled = drv->AcquireRecycledBundle();
      state.current_frame = std::move(recycled.cmds);
      state.current_d3d = std::move(recycled.d3d);
    } else {
      state.current_frame.Clear();
      state.current_d3d.Clear();
    }
    state.frame_streaming_vb_slices.clear();
    state.frame_streaming_ib_slices.clear();
    state.frame_streaming_ib_raw.clear();
    state.frame_referenced_tex_phys.clear();
    state.frame_referenced_vb_phys.clear();
    state.frame_referenced_ib_phys.clear();
    state.frame_referenced_rt_addrs.clear();
    state.last_vs_const_floats = 0u;
    state.last_vs_const_offset = 0u;
    state.last_vs_const_layout_hash = 0u;
    state.last_ps_const_floats = 0u;
    state.last_ps_const_offset = 0u;
    state.last_ps_const_layout_hash = 0u;
    state.chunks_emitted_this_frame = 0u;
    state.has_last_set_rt = false;
    state.has_last_set_ds = false;
    ResetSuppressionStateLocked(state);
    ++state.ref_epoch;
    if (!effective_discard) {
      state.telemetry.capture_frames += 1u;
      state.telemetry.const_pool_bytes_total +=
          static_cast<uint64_t>(bundle.d3d.const_pool.size()) * sizeof(float);
      state.telemetry.inline_vb_bytes_total +=
          static_cast<uint64_t>(bundle.d3d.inline_vb_bytes.size());
      ++state.frame_counter;
      if ((state.frame_counter % 60u) == 0u) {
        for (auto it = state.streaming_vb_phys.begin(); it != state.streaming_vb_phys.end();) {
          if (state.frame_counter > it->second.last_used_frame + 180u ||
              it->second.unchanged_frames > 16u) {
            state.vb_dirty_history.erase(it->first);
            it = state.streaming_vb_phys.erase(it);
            ++state.buf_cache_gen;
            state.telemetry.stream_vb_demotions += 1u;
          } else {
            ++it;
          }
        }
        for (auto it = state.vb_dirty_history.begin(); it != state.vb_dirty_history.end();) {
          if (state.frame_counter > it->second.last_dirty_frame + 120u) {
            it = state.vb_dirty_history.erase(it);
          } else {
            ++it;
          }
        }
        for (auto it = state.streaming_ib_phys.begin(); it != state.streaming_ib_phys.end();) {
          if (state.frame_counter > it->second.last_used_frame + 180u ||
              it->second.unchanged_frames > 16u) {
            state.ib_dirty_history.erase(it->first);
            it = state.streaming_ib_phys.erase(it);
            ++state.buf_cache_gen;
          } else {
            ++it;
          }
        }
        for (auto it = state.ib_dirty_history.begin(); it != state.ib_dirty_history.end();) {
          if (state.frame_counter > it->second.last_dirty_frame + 120u) {
            it = state.ib_dirty_history.erase(it);
          } else {
            ++it;
          }
        }
        for (auto it = state.recent_soft_evicted_vbs.begin();
             it != state.recent_soft_evicted_vbs.end();) {
          if (state.frame_counter > it->second.evicted_frame + kSoftEvictedTtlFrames) {
            it = state.recent_soft_evicted_vbs.erase(it);
          } else {
            ++it;
          }
        }
        for (auto it = state.recent_soft_evicted_ibs.begin();
             it != state.recent_soft_evicted_ibs.end();) {
          if (state.frame_counter > it->second.evicted_frame + kSoftEvictedTtlFrames) {
            it = state.recent_soft_evicted_ibs.erase(it);
          } else {
            ++it;
          }
        }
      }
    }
    // Preserve pending uploads and evictions across discard swaps (or absent driver).
    if (!effective_discard && drv != nullptr) {
      uploads = std::move(state.pending_uploads);
      state.pending_uploads.clear();
      state.pending_upload_indices.clear();
      buf_uploads = std::move(state.pending_buf_uploads);
      state.pending_buf_uploads.clear();
      state.pending_buf_upload_indices.clear();
    }
  }
  if (drv != nullptr) {
    const bool accepted =
        drv->SubmitNativeFrame(std::move(bundle), std::move(uploads), std::move(buf_uploads),
                               std::move(evictions), effective_discard);
    const bool any_post_evicted = !post_evicted_tex_phys.empty() || !post_evicted_vb_phys.empty() ||
                                  !post_evicted_ib_phys.empty() || !post_evicted_rt_addrs.empty();
    if (accepted) {
      if (any_post_evicted) {
        CaptureState& state = GetState();
        std::lock_guard<std::mutex> lock(state.mutex);
        for (uint32_t phys : post_evicted_tex_phys) {
          EraseEntriesForTexPhysLocked(state, phys);
        }
        for (uint32_t phys : post_evicted_vb_phys) {
          EraseEntriesForVbPhysLocked(state, phys);
          EraseEntriesForPhys(state.active_vb_version, phys, &state);
        }
        for (uint32_t phys : post_evicted_ib_phys) {
          EraseEntriesForIbPhysLocked(state, phys);
          EraseEntriesForPhys(state.active_ib_version, phys, &state);
        }
        for (uint32_t addr : post_evicted_rt_addrs) {
          state.rt_alias_addrs.erase(addr);
          state.depth_alias_addrs.erase(addr);
        }
        if (!post_evicted_rt_addrs.empty()) {
          ++state.tex_binding_cache_gen;
        }
      }
    } else if (any_post_evicted || !uploads.empty() || !buf_uploads.empty()) {
      // SubmitNativeFrame already consumed any non-empty evictions even on a concurrent discard,
      // so never re-queue post_evicted_* (prevents discard double-eviction). Still clear matching
      // capture upload state so Frame N+1 cleanly re-uploads evicted resources.
      if (!post_evicted_tex_phys.empty()) {
        uploads.erase(
            std::remove_if(uploads.begin(), uploads.end(),
                           [&](const TextureUploadCmd& u) {
                             return post_evicted_tex_phys.contains(u.phys_addr) ||
                                    (u.mip_phys_addr != 0u &&
                                     post_evicted_tex_phys.contains(u.mip_phys_addr));
                           }),
            uploads.end());
      }
      if (!post_evicted_vb_phys.empty() || !post_evicted_ib_phys.empty()) {
        buf_uploads.erase(
            std::remove_if(buf_uploads.begin(), buf_uploads.end(),
                           [&](const BufferUploadCmd& u) {
                             return u.is_index ? post_evicted_ib_phys.contains(u.phys_addr)
                                               : post_evicted_vb_phys.contains(u.phys_addr);
                           }),
            buf_uploads.end());
      }
      CaptureState& state = GetState();
      std::lock_guard<std::mutex> lock(state.mutex);
      for (uint32_t phys : post_evicted_tex_phys) {
        EraseEntriesForTexPhysLocked(state, phys);
      }
      for (uint32_t phys : post_evicted_vb_phys) {
        EraseEntriesForVbPhysLocked(state, phys);
        EraseEntriesForPhys(state.active_vb_version, phys, &state);
      }
      for (uint32_t phys : post_evicted_ib_phys) {
        EraseEntriesForIbPhysLocked(state, phys);
        EraseEntriesForPhys(state.active_ib_version, phys, &state);
      }
      for (uint32_t addr : post_evicted_rt_addrs) {
        state.rt_alias_addrs.erase(addr);
        state.depth_alias_addrs.erase(addr);
      }
      if (!post_evicted_rt_addrs.empty()) {
        ++state.tex_binding_cache_gen;
      }
      if (!uploads.empty()) {
        CoalesceTextureUploads(uploads, std::move(state.pending_uploads));
        state.pending_uploads = std::move(uploads);
        RebuildPendingUploadIndicesLocked(state);
      }
      if (!buf_uploads.empty()) {
        CoalesceBufferUploads(buf_uploads, std::move(state.pending_buf_uploads));
        state.pending_buf_uploads = std::move(buf_uploads);
        RebuildPendingBufUploadIndicesLocked(state);
      }
    }
    // Flush soft-watched pages into soft_dirty_pages_ on every swap (advancing age only on
    // accepted non-discard frames) outside state.mutex (EndSoftWatchFrame takes
    // watch_range_mutex_ -> SDK watch_mutex_).
    drv->EndSoftWatchFrame(accepted);
  }
}

void CaptureReset() {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  state.current_frame.Clear();
  state.current_d3d.Clear();
  state.pending_uploads.clear();
  state.pending_upload_indices.clear();
  state.pending_buf_uploads.clear();
  state.pending_buf_upload_indices.clear();
  state.pending_evictions.clear();
  state.pending_draw.active = false;
  g_pending_immediate_draw_active.store(false, std::memory_order_release);
  state.pending_draw.is_3d = false;
  state.pending_draw.has_decl = false;
  state.uploaded_tex_keys.clear();
  state.uploaded_vb_keys.clear();
  state.uploaded_ib_keys.clear();
  state.tex_span_mask.Clear();
  state.vb_span_mask.Clear();
  state.ib_span_mask.Clear();
  state.page_validation_cache.Clear();
  state.cached_phys_span = {};
  CaptureBumpProtectEpoch();
  state.active_vb_version.clear();
  state.active_ib_version.clear();
  state.frame_counter = 0u;
  state.ref_epoch = 1u;
  state.vb_dirty_history.clear();
  state.streaming_vb_phys.clear();
  state.frame_streaming_vb_slices.clear();
  state.ib_dirty_history.clear();
  state.streaming_ib_phys.clear();
  state.frame_streaming_ib_slices.clear();
  state.frame_streaming_ib_raw.clear();
  state.recent_soft_evicted_vbs.clear();
  state.recent_soft_evicted_ibs.clear();
  state.frame_referenced_tex_phys.clear();
  state.frame_referenced_vb_phys.clear();
  state.frame_referenced_ib_phys.clear();
  state.frame_referenced_rt_addrs.clear();
  state.pending_post_evict_tex_phys.clear();
  state.pending_post_evict_vb_phys.clear();
  state.pending_post_evict_ib_phys.clear();
  state.pending_post_evict_rt_addrs.clear();
  state.next_buf_version = 1u;
  state.last_write_dirty_gen = 0u;
  state.last_soft_dirty_gen = 0u;
  state.last_evicted_feedback_gen = 0u;
  state.dirty_watch_ranges_scratch.clear();
  state.evicted_tex_scratch.clear();
  state.evicted_vb_scratch.clear();
  state.evicted_ib_scratch.clear();
  state.dirty_tex_phys_scratch.clear();
  state.pre_evict_vb_phys_scratch.clear();
  state.dirty_small_vb_phys_scratch.clear();
  state.pre_evict_ib_phys_scratch.clear();
  state.dirty_small_ib_phys_scratch.clear();
  state.registered_shaders.clear();
  ClearShaderSummaryCacheLocked(state);
  state.dirty_tex_addrs.clear();
  state.known_rt_addrs.clear();
  state.rt_alias_addrs.clear();
  state.depth_alias_addrs.clear();
  state.last_vs_const_floats = 0u;
  state.last_vs_const_offset = 0u;
  state.last_vs_const_layout_hash = 0u;
  state.last_ps_const_floats = 0u;
  state.last_ps_const_offset = 0u;
  state.last_ps_const_layout_hash = 0u;
  for (FetchDescCacheEntry& e : state.fetch_desc_cache) {
    e.valid = false;
  }
  for (VertexDeclCacheEntry& e : state.vertex_decl_cache) {
    e.valid = false;
  }
  ++state.tex_binding_cache_gen;
  for (TexSlotCacheEntry& e : state.tex_slot_cache) {
    e = TexSlotCacheEntry{};
  }
  ++state.buf_cache_gen;
  for (VbHitCacheEntry& e : state.vb_hit_cache) {
    e = VbHitCacheEntry{};
  }
  for (IbHitCacheEntry& e : state.ib_hit_cache) {
    e = IbHitCacheEntry{};
  }
  state.last_blend_valid = false;
  state.last_ds_valid = false;
  state.last_raster_valid = false;
  state.chunks_emitted_this_frame = 0u;
  state.has_last_set_rt = false;
  state.has_last_set_ds = false;
  state.current_rt_w = kDefaultRtWidth;
  state.current_rt_h = kDefaultRtHeight;
  state.current_ds_w = kDefaultRtWidth;
  state.current_ds_h = kDefaultRtHeight;
  state.has_color_rt = true;
  state.has_depth_rt = true;
  state.in_begin_frame_tiling = false;
  state.suppress_internal_clears = false;
  state.suppress_tiling_resolves = false;
  state.tiling_active = false;
  ResetSuppressionStateLocked(state);
  RefreshLowSpecOptionsSnapshot();
  state.telemetry = {};
  state.cur_frame_untile_us = 0u;
  state.cur_frame_drain_us = 0u;
  state.cur_frame_tex_uploads = 0u;
  g_capture_tex_failed.store(0u, std::memory_order_relaxed);
  g_capture_tex_fail_logged.store(0u, std::memory_order_relaxed);
}

uint64_t CaptureProtectEpoch() noexcept {
  const uint64_t sdk_epoch = doa4::sdk::GuestMemoryAccessEpoch();
  if (sdk_epoch == 0u) {
    return 0u;
  }
  return sdk_epoch + g_local_protect_epoch.load(std::memory_order_acquire);
}

void CaptureBumpProtectEpoch() noexcept {
  g_local_protect_epoch.fetch_add(1u, std::memory_order_acq_rel);
}

uint64_t CaptureGetTexFailedCount() noexcept {
  return g_capture_tex_failed.load(std::memory_order_relaxed);
}

void CapturePhotoSaveMenuReadback(uint8_t* base, uint32_t menu_va, uint32_t state) {
  Doa4NativeGraphicsDriver* driver = ActiveNativeDriver();
  if (driver == nullptr || base == nullptr || menu_va == 0u || state != 3u) {
    return;
  }
  if (driver->IsGpuDiscardActive() || rex::savestate::IsGpuDiscardActive()) {
    return;
  }
  if (driver->PhysicalMemory() == nullptr || !doa4::sdk::IsGuestMapped(menu_va, 0x18u, false)) {
    return;
  }
  const int32_t build_save_image =
      LoadBeI32(rex::memory::GuestPtr(base, menu_va + kSaveMenuBuildSaveImageOffset));
  const int32_t thumbnails_enabled =
      LoadBeI32(rex::memory::GuestPtr(base, menu_va + kSaveMenuThumbnailsEnabledOffset));
  if (build_save_image == 0 || thumbnails_enabled == 0) {
    return;
  }

  auto readback_argb8888_tex = [&](uint32_t tex_va, uint32_t fallback_w, uint32_t fallback_h) {
    Doa4NativeGraphicsDriver* cur_driver = ActiveNativeDriver();
    if (cur_driver == nullptr || cur_driver->IsGpuDiscardActive() ||
        rex::savestate::IsGpuDiscardActive()) {
      return;
    }
    if (tex_va == 0u || !doa4::sdk::IsGuestMapped(tex_va, 0x28u, false)) {
      return;
    }
    uint32_t w = 0u;
    uint32_t h = 0u;
    ReadGuestTexDims(base, tex_va, w, h);
    if (w == 0u || h == 0u) {
      w = fallback_w;
      h = fallback_h;
    }
    const uint32_t raw_base =
        LoadBeU32(rex::memory::GuestPtr(base, tex_va + kTexFetchBaseAddrOffset)) & 0xFFFFF000u;
    if (raw_base == 0u) {
      return;
    }
    const uint32_t phys_base = GuestVaToPhys(raw_base);
    const size_t tiled_bytes = ComputeXenosArgb8888TiledBytes(w, h);
    if (tiled_bytes == 0u || tiled_bytes > kPhysicalMemWindowBytes) {
      return;
    }
    std::vector<uint8_t> rgba8;
    if (!cur_driver->ReadbackRtAliasToRgba8(tex_va, w, h, rgba8)) {
      return;
    }
    cur_driver = ActiveNativeDriver();
    if (cur_driver == nullptr || cur_driver->IsGpuDiscardActive() ||
        rex::savestate::IsGpuDiscardActive()) {
      return;
    }
    rex::IPhysicalMemory* cur_phys = cur_driver->PhysicalMemory();
    if (cur_phys == nullptr) {
      return;
    }
    std::vector<uint8_t> tiled(tiled_bytes, 0u);
    if (!PackRgba8ToXenosArgb8888Tiled(rgba8.data(), w, h, tiled.data(), tiled.size())) {
      return;
    }
    auto span = cur_phys->GetWritablePhysicalSpan(
        rex::PhysicalRange{phys_base, static_cast<uint32_t>(tiled.size())});
    if (!span) {
      return;
    }
    DOA4_RB_ANNOUNCE(span->data(), tiled.size());
    std::memcpy(span->data(), tiled.data(), tiled.size());
  };

  const uint32_t thumb_va = LoadBeU32(rex::memory::GuestPtr(base, kGlobalSaveThumbnailTexture));
  readback_argb8888_tex(thumb_va, 64u, 64u);
  const uint32_t accum_va = LoadBeU32(rex::memory::GuestPtr(base, kGlobalSubframeAccumTexture));
  readback_argb8888_tex(accum_va, kDefaultRtWidth, kDefaultRtHeight);
}

void CapturePhotoAutofocusReadback(uint8_t* base) {
  Doa4NativeGraphicsDriver* driver = ActiveNativeDriver();
  if (driver == nullptr || base == nullptr) {
    return;
  }
  if (driver->IsGpuDiscardActive() || rex::savestate::IsGpuDiscardActive()) {
    return;
  }
  rex::IPhysicalMemory* phys = driver->PhysicalMemory();
  if (phys == nullptr) {
    return;
  }
  const uint32_t cur_set = LoadBeU32(rex::memory::GuestPtr(base, kGlobalPhotoAutofocusSetIndex));
  const uint32_t read_set = (cur_set ^ 1u) & 1u;
  const uint32_t table_base =
      kGlobalPhotoAutofocusTextures + read_set * kPhotoAutofocusPointCount * 4u;

  std::array<uint32_t, kPhotoAutofocusPointCount> tex_addrs{};
  uint32_t non_null = 0u;
  for (uint32_t i = 0u; i < kPhotoAutofocusPointCount; ++i) {
    tex_addrs[i] = LoadBeU32(rex::memory::GuestPtr(base, table_base + i * 4u));
    if (tex_addrs[i] != 0u) {
      ++non_null;
    }
  }
  if (non_null == 0u) {
    return;
  }

  std::vector<float> values;
  if (!driver->ReadbackRtAliasR32FBatch(tex_addrs, values) ||
      values.size() != kPhotoAutofocusPointCount) {
    return;
  }
  driver = ActiveNativeDriver();
  if (driver == nullptr || driver->IsGpuDiscardActive() ||
      rex::savestate::IsGpuDiscardActive()) {
    return;
  }
  phys = driver->PhysicalMemory();
  if (phys == nullptr) {
    return;
  }

  for (uint32_t i = 0u; i < kPhotoAutofocusPointCount; ++i) {
    const uint32_t tex_va = tex_addrs[i];
    if (tex_va == 0u || !doa4::sdk::IsGuestMapped(tex_va, 0x28u, false)) {
      continue;
    }
    const uint32_t raw_base =
        LoadBeU32(rex::memory::GuestPtr(base, tex_va + kTexFetchBaseAddrOffset)) & 0xFFFFF000u;
    if (raw_base == 0u) {
      continue;
    }
    const uint32_t phys_base = GuestVaToPhys(raw_base);
    auto span = phys->GetWritablePhysicalSpan(rex::PhysicalRange{phys_base, 4u});
    if (!span) {
      continue;
    }
    const uint32_t be_val = PackR32FloatToXenosBe32(values[i]);
    DOA4_RB_ANNOUNCE(span->data(), sizeof(be_val));
    std::memcpy(span->data(), &be_val, sizeof(be_val));
  }
}

void CapturePhotoFocusDepthReadback(uint8_t* base) {
  Doa4NativeGraphicsDriver* driver = ActiveNativeDriver();
  if (driver == nullptr || !driver->HasSurface() || base == nullptr) {
    return;
  }
  if (driver->IsGpuDiscardActive() || rex::savestate::IsGpuDiscardActive()) {
    return;
  }
  rex::IPhysicalMemory* phys = driver->PhysicalMemory();
  if (phys == nullptr) {
    return;
  }
  const uint32_t pending =
      LoadBeU32(rex::memory::GuestPtr(base, kGlobalPhotoFocusDepthReadPending));
  if (pending == 0u) {
    return;
  }
  const uint32_t scene_depth_va = LoadBeU32(rex::memory::GuestPtr(base, kGlobalSceneDepthTexture));
  const uint32_t focus_depth_va =
      LoadBeU32(rex::memory::GuestPtr(base, kGlobalPhotoFocusDepthTexture));
  if (scene_depth_va == 0u || focus_depth_va == 0u ||
      !doa4::sdk::IsGuestMapped(focus_depth_va, 0x28u, false)) {
    return;
  }
  const uint32_t raw_base =
      LoadBeU32(rex::memory::GuestPtr(base, focus_depth_va + kTexFetchBaseAddrOffset)) &
      0xFFFFF000u;
  if (raw_base == 0u) {
    return;
  }
  const uint32_t phys_base = GuestVaToPhys(raw_base);
  const int32_t anchor_x = LoadBeI32(rex::memory::GuestPtr(base, kGlobalPhotoFocusAnchorX));
  const int32_t anchor_y = LoadBeI32(rex::memory::GuestPtr(base, kGlobalPhotoFocusAnchorY));
  const float u = std::clamp(static_cast<float>(anchor_x) / 1280.0f, 0.0f, 1.0f);
  const float v = std::clamp(static_cast<float>(anchor_y) / 720.0f, 0.0f, 1.0f);

  float depth_val = 1.0f;
  if (!driver->ReadbackDepthSampleR32F(scene_depth_va, u, v, depth_val)) {
    return;
  }
  driver = ActiveNativeDriver();
  if (driver == nullptr || driver->IsGpuDiscardActive() ||
      rex::savestate::IsGpuDiscardActive()) {
    return;
  }
  phys = driver->PhysicalMemory();
  if (phys == nullptr) {
    return;
  }
  auto span = phys->GetWritablePhysicalSpan(rex::PhysicalRange{phys_base, 4u});
  if (!span) {
    return;
  }
  const uint32_t be_val = PackR32FloatToXenosBe32(depth_val);
  DOA4_RB_ANNOUNCE(span->data(), sizeof(be_val));
  std::memcpy(span->data(), &be_val, sizeof(be_val));
}

CaptureTelemetry CaptureGetTelemetry() noexcept {
  CaptureState& state = GetState();
  std::lock_guard<std::mutex> lock(state.mutex);
  return state.telemetry;
}

}  // namespace doa4::native_render
