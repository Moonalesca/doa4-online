// The DOA3 one-pick import's ImGui view. See doa4_doa3_import_view.h.

#include "doa4_doa3_import_view.h"

#include <imgui.h>

#include <string>

#include "doa4_utf8.h"

namespace doa4::doa3_import {

namespace {

void Wrapped(const std::string& text, const ImVec4* color = nullptr) {
  ImGui::PushTextWrapPos(0.0f);
  if (color) {
    ImGui::TextColored(*color, "%s", text.c_str());
  } else {
    ImGui::TextUnformatted(text.c_str());
  }
  ImGui::PopTextWrapPos();
}

void Notes(const DrawHooks& hooks) {
  for (const std::string& note : hooks.notes) {
    if (!note.empty()) Wrapped(note);
  }
}

void Section(Flow& flow, const DrawHooks& hooks) {
  Wrapped(std::string(kSectionTitle));
  // Copy per frame: DownloadNote() returns a reference into a cache that the next Finish resets.
  const std::string note = flow.DownloadNote();
  if (!note.empty()) Wrapped(note);
  ImGui::BeginDisabled(!hooks.enabled);
  if (ImGui::Button("Choose disc image (.iso)...##doa3")) hooks.defer([&flow] { flow.ChooseImage(); });
  ImGui::SameLine();
  ImGui::AlignTextToFramePadding();
  ImGui::TextUnformatted("or");
  ImGui::SameLine();
  if (ImGui::Button("Choose DOA3 folder...##doa3")) hooks.defer([&flow] { flow.ChooseFolder(); });
  ImGui::EndDisabled();
  DrawDoa3ChosenLine(flow);
  if (!flow.source().empty() && hooks.enabled) {
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear##doa3")) flow.Clear();
  }
  Notes(hooks);
}

}  // namespace

void DrawDoa3ChosenLine(const Flow& flow) {
  if (flow.source().empty()) return;
  Wrapped(std::string(kChosenPrefix) + Utf8(flow.source()));
}

void DrawDoa3Import(Flow& flow, const DrawHooks& hooks) {
  const ImVec4 red(1.0f, 0.45f, 0.4f, 1.0f), green(0.55f, 0.9f, 0.55f, 1.0f);
  // Distinct ID scope so DOA2U and DOA3 sections on the same Esc -> Extras tab never collide on button labels.
  ImGui::PushID("doa3_import");
  switch (flow.stage()) {
    case Stage::kChoose:
      Section(flow, hooks);
      if (hooks.start_import) {
        ImGui::BeginDisabled(!hooks.enabled || flow.source().empty());
        const std::string label = (hooks.import_label.empty() ? std::string("Import") : hooks.import_label) + "##doa3";
        if (ImGui::Button(label.c_str())) hooks.defer(hooks.start_import);
        ImGui::EndDisabled();
      }
      if (!hooks.enabled && !hooks.disabled_text.empty()) Wrapped(hooks.disabled_text);
      break;
    case Stage::kQueued:
    case Stage::kRunning: {
      Wrapped(std::string(kSectionTitle));
      DrawDoa3ChosenLine(flow);
      const Progress& p = flow.progress();
      ImGui::ProgressBar(float(ProgressFraction(p)), ImVec2(-1.0f, 0.0f));
      Wrapped(ProgressText(p));
      if (ImGui::Button("Cancel##doa3")) flow.Cancel();
      break;
    }
    case Stage::kResult: {
      Wrapped(std::string(kSectionTitle));
      const bool ready = flow.result() && flow.result()->outcome == Outcome::kReady;
      for (const std::string& line : flow.ResultLines()) Wrapped(line, ready ? &green : &red);
      Notes(hooks);
      if (ready && hooks.restart && ImGui::Button("Restart now##doa3")) hooks.restart();
      if (flow.back_offered() && ImGui::Button("Choose another...##doa3")) flow.Back();
      break;
    }
  }
  ImGui::PopID();
}

}  // namespace doa4::doa3_import
