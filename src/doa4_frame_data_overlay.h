// Local-only ImGui overlay that renders live DOA4 frame data (Simple and Detailed modes)
// styled to match Dead or Alive 4's native 2005 Xbox 360 fight HUD.
//
// Owned by DeadOrAlive4App: created only while the mode is Simple or Detailed,
// destroyed when Off so the presenter returns to direct GPU-thread presents with
// zero overhead. Display-only (NeedsContinuousPaint() == false).

#pragma once

#include "doa4_sdk.h"

struct ImFontAtlas;

namespace doa4 {

// Registers crisp geometric sans-serif TrueType fonts (bold + regular) into ImGui's font atlas
// at startup so the frame data HUD matches DOA4's native fight typography.
void AddFrameDataFonts(ImFontAtlas* atlas);

class FrameDataOverlayDialog : public doa4::ui::ImGuiDialog {
 public:
  explicit FrameDataOverlayDialog(rex::ui::IUISystem* ui);
  ~FrameDataOverlayDialog() override = default;

  bool NeedsContinuousPaint() const override { return false; }

 protected:
  void OnDraw(ImGuiIO& io) override;
};

}  // namespace doa4
