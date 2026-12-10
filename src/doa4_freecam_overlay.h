// Toggleable ImGui Controls HUD for Free Camera mode.
//
// Owned by DeadOrAlive4App via ManagedDialog: attached only while Free Camera
// is active and its HUD is visible (destroyed immediately when hidden or exited
// so idle gameplay pays zero UI-thread presentation overhead).
// CaptureGuestOutput captures the guest backbuffer before ImGui draws, so this
// overlay never appears in saved photos.
#pragma once

#include "doa4_sdk.h"

namespace doa4 {

class FreeCamOverlayDialog : public doa4::ui::ImGuiDialog {
 public:
  explicit FreeCamOverlayDialog(rex::ui::IUISystem* ui);
  ~FreeCamOverlayDialog() override = default;

  bool NeedsContinuousPaint() const override { return false; }

 protected:
  void OnDraw(ImGuiIO& io) override;
};

}  // namespace doa4
