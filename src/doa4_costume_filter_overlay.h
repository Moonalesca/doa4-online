// ImGui overlay rendering the sleek metallic DOA4-style Costume Set Filter badge
// (ALL / DOA4 / DOA2U / DOA3 / DOAX2) with blinking left/right arrows in the top-right
// corner of each active player's character portrait box during costume select.
//
// Owned by DeadOrAlive4App: attached only while at least one player's badge is visible
// so matches and menus run with zero overlay overhead.

#pragma once

#include "doa4_sdk.h"

struct ImFontAtlas;

namespace doa4 {

// Registers a crisp bold sans-serif font (Arial Bold / Segoe UI Bold / Liberation Sans Bold)
// in the shared ImGui font atlas so the Costume Set Filter badge matches DOA4's PLAYER 1 plate.
void AddCostumeBadgeFont(ImFontAtlas* atlas);

class CostumeFilterOverlayDialog : public doa4::ui::ImGuiDialog {
 public:
  explicit CostumeFilterOverlayDialog(rex::ui::IUISystem* ui);
  ~CostumeFilterOverlayDialog() override = default;

  bool NeedsContinuousPaint() const override { return false; }

 protected:
  void OnDraw(ImGuiIO& io) override;
};

}  // namespace doa4
