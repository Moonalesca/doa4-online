// Diagnostic ImGui overlay for DOA4 — fiber scheduler health, audio, etc.
// Installed from DeadOrAlive4App::OnCreateDialogs.

#pragma once

#include "doa4_sdk.h"

namespace doa4 {

class DiagOverlayDialog : public doa4::ui::ImGuiDialog {
 public:
  explicit DiagOverlayDialog(rex::ui::IUISystem* ui);
  ~DiagOverlayDialog() override = default;

 protected:
  void OnDraw(ImGuiIO& io) override;

 private:
  static constexpr int kHistory = 120;  // ~2 minutes at 1 Hz sample rate
  float swaps_history_[kHistory] = {};
  float gpu_ms_history_[kHistory] = {};
  float audio_depth_history_[kHistory] = {};
  int   history_idx_ = 0;
  unsigned long long last_seen_total_ = 0;
};

}  // namespace doa4
