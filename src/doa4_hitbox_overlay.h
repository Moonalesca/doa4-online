// Local-only ImGui overlay that renders DOA4 hitboxes (red) and hurtboxes
// (yellow) live during matches.
//
// Owned by DeadOrAlive4App: created only while the toggle is on, destroyed when
// off so the presenter returns to direct GPU-thread presents with zero overhead.
// Display-only (NeedsContinuousPaint() == false): repaints once per guest frame.

#pragma once

#include "doa4_guest.h"
#include "doa4_sdk.h"

namespace doa4 {

class HitboxOverlayDialog : public doa4::ui::ImGuiDialog {
 public:
  HitboxOverlayDialog(rex::ui::IUISystem* ui, const GuestBytes* guest);
  ~HitboxOverlayDialog() override = default;

  bool NeedsContinuousPaint() const override { return false; }

 protected:
  void OnDraw(ImGuiIO& io) override;

 private:
  const GuestBytes* guest_ = nullptr;
};

}  // namespace doa4
