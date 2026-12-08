#include "doa4_freecam_overlay.h"

#include <imgui.h>

#include <string>

#include "doa4_display.h"
#include "doa4_freecam_binds.h"
#include "doa4_freecam_runtime.h"
#include "doa4_hotkeys.h"

namespace doa4 {

FreeCamOverlayDialog::FreeCamOverlayDialog(rex::ui::IUISystem* ui) : doa4::ui::ImGuiDialog(ui) {}

void FreeCamOverlayDialog::OnDraw(ImGuiIO& io) {
  const freecam::runtime::LiveHudSnapshot snap = freecam::runtime::GetHudSnapshot();
  if (!snap.active || !snap.hud_visible) return;

  const freecam::PadBindTable pad = freecam::runtime::GetPadBinds();
  const freecam::KeyBindTable keys = freecam::runtime::GetKeyBinds();
  const std::string toggle_key =
      rex::cvar::Query<std::string>(hotkeys::kHotkeys[hotkeys::kFreeCam].cvar);
  const std::string photo_key =
      rex::cvar::Query<std::string>(hotkeys::kHotkeys[hotkeys::kPhoto].cvar);

  const freecam::HudView view = freecam::BuildHudView(
      snap.last_device, pad, keys, toggle_key, photo_key, snap.paused, snap.speed,
      snap.fov_deg, snap.roll_deg, snap.game_hud_hidden);

  constexpr ImGuiWindowFlags kFlags =
      ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoNav |
      ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
      ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBringToFrontOnFocus;

  const float font = ImGui::GetFontSize();
  const float pad_xy = display::MenuPx(10.0f, font);
  const float margin = display::MenuPx(14.0f, font);

  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, display::MenuPx(6.0f, font));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(pad_xy, display::MenuPx(6.0f, font)));
  ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.06f, 0.07f, 0.09f, 0.72f));
  ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.45f, 0.75f, 0.95f, 0.45f));

  // 1. Top-center status pill.
  ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, margin), ImGuiCond_Always,
                          ImVec2(0.5f, 0.0f));
  if (ImGui::Begin("##doa4_freecam_status", nullptr, kFlags)) {
    const ImVec4 status_col = snap.paused ? ImVec4(1.0f, 0.82f, 0.35f, 1.0f)
                                          : ImVec4(0.65f, 0.90f, 1.0f, 1.0f);
    ImGui::TextColored(status_col, "%s", view.status_line.c_str());
  }
  ImGui::End();

  // 2. Bottom-left compact controls legend.
  ImGui::SetNextWindowPos(ImVec2(margin, io.DisplaySize.y - margin), ImGuiCond_Always,
                          ImVec2(0.0f, 1.0f));
  if (ImGui::Begin("##doa4_freecam_controls", nullptr, kFlags)) {
    const ImVec4 key_col(1.0f, 0.86f, 0.42f, 1.0f);
    const ImVec4 act_col(0.92f, 0.94f, 0.97f, 1.0f);
    const float col_w = display::MenuPx(120.0f, font);
    if (ImGui::BeginTable("freecam_hud_tbl", 2, ImGuiTableFlags_SizingFixedFit)) {
      ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed, col_w);
      ImGui::TableSetupColumn("Action");
      for (const freecam::HudRow& row : view.rows) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(key_col, "%s", row.control.c_str());
        ImGui::TableNextColumn();
        ImGui::TextColored(act_col, "%s", row.action.c_str());
      }
      ImGui::EndTable();
    }
  }
  ImGui::End();

  ImGui::PopStyleColor(2);
  ImGui::PopStyleVar(2);
}

}  // namespace doa4
