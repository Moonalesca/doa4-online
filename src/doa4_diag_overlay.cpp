// Diagnostic ImGui overlay for DOA4. Combines:
//   * Fiber scheduler snapshot from the [doa4][Prof] 1Hz sampler in
//     doa4_debug_hooks.cpp (via doa4_get_profile_snapshot).
//   * GPU timing stats via REX_INTERFACE(rex::gpu::IXenosTitleControl) and
//     ImGui framerate/frame time.
//   * Audio output queue stats via REX_INTERFACE(rex::netplay::IAudioTitleControl).
//
// Pure consumer — no game-side behavior changes.

#include "doa4_diag_overlay.h"

#include <imgui.h>

#include <cinttypes>
#include <cstdio>

#include <rex/gpu/xenos_title_control.h>
#include <rex/netplay/audio_control.h>
#include <rex/pace_stats.h>

#include "net/np_session.h"

extern "C" {

struct Doa4ProfileSnapshot {
  unsigned long long swaps_per_sec;
  unsigned long long total_swaps;
  unsigned long long sample_dt_ms;
  unsigned long long fiber_count;
  unsigned long long stalled_over_100ms;
  unsigned long long stalled_over_500ms;
  unsigned long long worst_age_ms;
  unsigned int       worst_buf;
};

void doa4_get_profile_snapshot(Doa4ProfileSnapshot* out);

}  // extern "C"

namespace doa4 {

DiagOverlayDialog::DiagOverlayDialog(rex::ui::IUISystem* ui)
    : doa4::ui::ImGuiDialog(ui) {}

void DiagOverlayDialog::OnDraw(ImGuiIO& io) {
  // ---- Fiber sampler snapshot (already 1 Hz, just read) ----
  Doa4ProfileSnapshot s{};
  doa4_get_profile_snapshot(&s);

  // ---- GPU timing stats (IXenosTitleControl) ----
  rex::pace_stats::GpuTimingStats gpu{};
  bool has_gpu = false;
  if (auto* xenos = REX_INTERFACE(rex::gpu::IXenosTitleControl)) {
    has_gpu = xenos->GetGpuTimingStats(&gpu);
  }

  // ---- Audio output stats (IAudioTitleControl) ----
  uint64_t silence_fills = 0;
  uint32_t queue_depth = 0;
  float prod_rate = 1.0f;
  rex::netplay::AudioOutputInfo audio_info{};
  bool has_audio = false;
  if (auto* audio = REX_INTERFACE(rex::netplay::IAudioTitleControl)) {
    has_audio = true;
    audio->GetOutputStats(&silence_fills, &queue_depth);
    prod_rate = audio->GetProductionRate();
    audio_info = audio->GetOutputInfo();
  }

  if (s.total_swaps != last_seen_total_) {
    last_seen_total_ = s.total_swaps;
    swaps_history_[history_idx_] = static_cast<float>(s.swaps_per_sec);
    gpu_ms_history_[history_idx_] = has_gpu ? static_cast<float>(gpu.gpu_frame_ms) : 0.0f;
    audio_depth_history_[history_idx_] = static_cast<float>(queue_depth);
    history_idx_ = (history_idx_ + 1) % kHistory;
  }

  // ---- Draw window ----
  ImGui::SetNextWindowPos(ImVec2(10, 300), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(340, 420), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowBgAlpha(0.6f);
  if (ImGui::Begin("DOA4 Diagnostics##doa4diag", nullptr,
                   ImGuiWindowFlags_NoCollapse)) {

    if (ImGui::CollapsingHeader("Fiber scheduler", ImGuiTreeNodeFlags_DefaultOpen)) {
      ImGui::Text("Swaps/sec    : %llu", s.swaps_per_sec);
      ImGui::Text("Total swaps  : %llu", s.total_swaps);
      ImGui::Text("Active fibers: %llu", s.fiber_count);
      ImGui::Text("Stalled >100ms: %llu   >500ms: %llu",
                  s.stalled_over_100ms, s.stalled_over_500ms);
      ImGui::Text("Worst age    : %llu ms (buf %#010x)",
                  s.worst_age_ms, s.worst_buf);
      char overlay[32];
      std::snprintf(overlay, sizeof(overlay), "%llu /s", s.swaps_per_sec);
      ImGui::PlotLines("##swapsHist", swaps_history_, kHistory, history_idx_,
                       overlay, 0.0f, 1000.0f, ImVec2(320, 60));
      if (s.stalled_over_500ms > 0) {
        ImGui::TextColored(ImVec4(1.f, 0.4f, 0.4f, 1.f),
                           "WARNING: %llu fibers stalled >500ms",
                           s.stalled_over_500ms);
      }
    }

    if (ImGui::CollapsingHeader("GPU", ImGuiTreeNodeFlags_DefaultOpen)) {
      const float fps = io.Framerate;
      const float frame_ms = fps > 0.0f ? (1000.0f / fps) : 0.0f;
      ImGui::Text("Host FPS     : %.1f (%.2f ms)", fps, frame_ms);
      if (has_gpu) {
        if (gpu.gpu_timestamps_valid) {
          ImGui::Text("GPU frame    : %.2f ms (draw %.2f, resolve %.2f)",
                      gpu.gpu_frame_ms, gpu.gpu_draw_ms, gpu.gpu_resolve_ms);
          ImGui::Text("GPU zones    : rt %.2f, tex %.2f, up %.2f, swap %.2f",
                      gpu.gpu_rt_ms, gpu.gpu_tex_ms, gpu.gpu_upload_ms, gpu.gpu_swap_ms);
        } else {
          ImGui::Text("GPU frame    : n/a");
        }
        ImGui::Text("GPU CPU ms   : %.2f ms/frame", gpu.gpu_thread_cpu_ms);
        ImGui::Text("Submissions  : %" PRIu64 " (window %" PRIu64 ")",
                    gpu.command_submissions, gpu.window_submissions);
        ImGui::Text("Swaps/Present: %" PRIu64 " / %" PRIu64,
                    gpu.guest_swap_count, gpu.host_present_count);
        ImGui::Text("Uploads      : %" PRIu64 " (%.1f MB, prefetch %" PRIu64 ")",
                    gpu.upload_calls, gpu.upload_bytes / (1024.0 * 1024.0), gpu.prefetch_pages);
      } else {
        ImGui::TextDisabled("GPU stats unavailable");
      }
      char overlay[32];
      std::snprintf(overlay, sizeof(overlay), "%.2f ms", has_gpu ? gpu.gpu_frame_ms : 0.0);
      ImGui::PlotLines("##gpuHist", gpu_ms_history_, kHistory, history_idx_,
                       overlay, 0.0f, 0.0f, ImVec2(320, 50));
    }

    if (ImGui::CollapsingHeader("Audio", ImGuiTreeNodeFlags_DefaultOpen)) {
      if (has_audio) {
        ImGui::Text("Buffer queue   : %u frames", queue_depth);
        ImGui::Text("Silence fills  : %" PRIu64, silence_fills);
        ImGui::Text("Prod rate      : %.3f", prod_rate);
        ImGui::Text("Channels       : %u stream / %u device",
                    static_cast<unsigned>(audio_info.stream_channels),
                    static_cast<unsigned>(audio_info.device_channels));
      } else {
        ImGui::TextDisabled("Audio stats unavailable");
      }
      char overlay[32];
      std::snprintf(overlay, sizeof(overlay), "%u q", queue_depth);
      ImGui::PlotLines("##audioHist", audio_depth_history_, kHistory, history_idx_,
                       overlay, 0.0f, 0.0f, ImVec2(320, 50));
    }

    // Online session timings (the frame hook's buckets of the last frame; Task 14). Offline: no section.
    if (doa4::np::Online() && ImGui::CollapsingHeader("Netplay", ImGuiTreeNodeFlags_DefaultOpen)) {
      const doa4::np::NetTiming t = doa4::np::LastTiming();
      ImGui::Text("Frame          : %d", static_cast<int>(t.frame));
      ImGui::Text("Delay          : %d frames", t.delay);
      ImGui::Text("Ping           : %.1f ms", t.ping_ms);
      ImGui::Text("Frames ahead   : %.2f", t.frames_ahead);
      ImGui::Text("Net            : %.0f us", t.net_us);
      ImGui::Text("Wait           : %.0f us", t.wait_us);
      ImGui::Text("Pacer          : %.0f us", t.pacer_us);
      ImGui::Text("Hook           : %.0f us", t.hook_us);
      ImGui::Text("Checksum       : %.0f us", t.hash_us);
      ImGui::Text("Holds          : %u", static_cast<unsigned>(t.holds));
    }
  }
  ImGui::End();
}

}  // namespace doa4
