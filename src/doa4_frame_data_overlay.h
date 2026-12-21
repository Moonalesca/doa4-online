// Local-only Tekken 8-style ImGui overlay that renders live DOA4 frame data
// (Simple and Detailed modes) during matches.
//
// Owned by DeadOrAlive4App: created only while the mode is Simple or Detailed,
// destroyed when Off so the presenter returns to direct GPU-thread presents with
// zero overhead. Display-only (NeedsContinuousPaint() == false).

#pragma once

#include "doa4_sdk.h"

namespace doa4 {

class FrameDataOverlayDialog : public doa4::ui::ImGuiDialog {
 public:
  explicit FrameDataOverlayDialog(rex::ui::IUISystem* ui);
  ~FrameDataOverlayDialog() override = default;

  bool NeedsContinuousPaint() const override { return false; }

 protected:
  void OnDraw(ImGuiIO& io) override;
};

}  // namespace doa4
